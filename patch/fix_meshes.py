#!/usr/bin/env python3
import os, sys, struct, lz4.block, UnityPy, time

def read_unityfs(d):
    assert d.startswith(b'UnityFS\0')
    p=8; ver=struct.unpack_from('>I',d,p)[0]; p+=4
    e=d.index(b'\0',p); v1=d[p:e]; p=e+1
    e=d.index(b'\0',p); v2=d[p:e]; p=e+1
    size_off=p; total=struct.unpack_from('>q',d,p)[0]; p+=8
    cbi_off=p; cbi,ubi,flags=struct.unpack_from('>III',d,p); p+=12
    hdr_end=p; ha=(p+15)//16*16
    at_end=bool(flags&0x80)
    bi_off=(len(d)-cbi) if at_end else ha
    bi=lz4.block.decompress(d[bi_off:bi_off+cbi],uncompressed_size=ubi) if (flags&0x3f) in (2,3) else d[bi_off:bi_off+cbi]
    nb=struct.unpack_from('>i',bi,16)[0]; q=20; blocks=[]
    for i in range(nb):
        us,cs,fl=struct.unpack_from('>IIH',bi,q); q+=10; blocks.append((us,cs,fl))
    nc=struct.unpack_from('>i',bi,q)[0]; q+=4; nodes=[]
    for i in range(nc):
        o,s,fl=struct.unpack_from('>qqI',bi,q); q+=20; e=bi.index(b'\0',q); nm=bi[q:e].decode('latin1'); q=e+1
        nodes.append((o,s,fl,nm))
    assert q==len(bi)
    pos=ha if at_end else bi_off+cbi
    data_end=bi_off if at_end else len(d)
    raw=bytearray()
    for us,cs,fl in blocks:
        rb=d[pos:pos+cs]; pos+=cs
        raw += lz4.block.decompress(rb,uncompressed_size=us) if (fl&0x3f) in (2,3) else rb
    assert pos==data_end
    return dict(hdr=d[:hdr_end],size_off=size_off,cbi_off=cbi_off,hdr_end=hdr_end,flags=flags,v1=v1,v2=v2,nodes=nodes,raw=bytes(raw))

def build_unityfs(u,raw):
    BMAX=131072; blocks=[]; data=bytearray()
    for off in range(0,len(raw),BMAX):
        chunk=raw[off:off+BMAX]
        comp=lz4.block.compress(chunk,store_size=False,mode='default')
        data+=comp; blocks.append((len(chunk),len(comp),3))
    bi=bytearray(b'\0'*16)
    bi+=struct.pack('>i',len(blocks))
    for us,cs,fl in blocks: bi+=struct.pack('>IIH',us,cs,fl)
    bi+=struct.pack('>i',len(u['nodes']))
    for o,s,fl,nm in u['nodes']:
        bi+=struct.pack('>qqI',o,s,fl)+nm.encode()+b'\0'
    bic=lz4.block.compress(bytes(bi),store_size=False,mode='default')
    ha=(u['hdr_end']+15)//16*16
    new_size=ha+len(bic)+len(data)
    h=bytearray(u['hdr'])
    struct.pack_into('>q',h,u['size_off'],new_size)
    struct.pack_into('>III',h,u['cbi_off'],len(bic),len(bi),(u['flags'] & ~0x3f & ~0x80)|3)
    out=bytes(h)+b'\0'*(ha-u['hdr_end'])+bic+bytes(data)
    assert len(out)==new_size
    return out

def patch_file(path, target_pids):
    d=open(path,'rb').read()
    u=read_unityfs(d)
    raw=bytearray(u['raw'])
    env=UnityPy.load(path)
    # find serialized file node
    bun=list(env.files.values())[0]
    sfs=[f for f in bun.files.values() if hasattr(f,'objects')]
    assert len(sfs)==1, (path,len(sfs))
    sf=sfs[0]
    # node containing serialized file: match by size == sf.header.file_size
    fsz=sf.header.file_size
    node_off=None
    for o,s,fl,nm in u['nodes']:
        if fl==4 and s==fsz:
            node_off=o; break
    if node_off is None:
        # try first node
        node_off=u['nodes'][0][0]
    ms,fs,ver,do=struct.unpack_from('>IIII',raw,node_off)
    assert fs==fsz, (path,fs,fsz)
    meta_start=node_off+20; meta_end=meta_start+ms
    entries=bytearray(); pids=[]
    for pid,o in sf.objects.items():
        entries+=struct.pack('<qIIi',pid,o.byte_start-do,o.byte_size,o.type_id)
        pids.append(pid)
    entries_start=raw.find(bytes(entries), meta_start, meta_end)
    assert entries_start>=0, ('entries not found',path)
    patched=0
    for i,pid in enumerate(pids):
        if pid in target_pids:
            off=entries_start+i*20+12
            old=struct.unpack_from('<I',raw,off)[0]
            assert old>=4, (path,pid,old)
            struct.pack_into('<I',raw,off,old-4)
            patched+=1
    assert patched==len(target_pids), (path,patched,len(target_pids))
    out=build_unityfs(u,bytes(raw))
    open(path,'wb').write(out)
    return len(d),len(out),patched

if __name__=='__main__':
    import json
    data=json.load(open(sys.argv[1]))
    for path,pids in data.items():
        a,b,n=patch_file(path,set(pids))
        print('PATCH',path,n,a,'->',b,flush=True)
