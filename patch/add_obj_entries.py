#!/usr/bin/env python3
import struct, lz4.block, UnityPy, zipfile, os, sys

def read_unityfs(d):
    p=8; ver=struct.unpack_from('>I',d,p)[0]; p+=4
    e=d.index(b'\0',p); v1=d[p:e]; p=e+1; e=d.index(b'\0',p); v2=d[p:e]; p=e+1
    size_off=p; total=struct.unpack_from('>q',d,p)[0]; p+=8
    cbi_off=p; cbi,ubi,flags=struct.unpack_from('>III',d,p); p+=12
    hdr_end=p; ha=(p+15)//16*16
    bi=lz4.block.decompress(d[ha:ha+cbi],uncompressed_size=ubi) if (flags&0x3f) in (2,3) else d[ha:ha+cbi]
    nb=struct.unpack_from('>i',bi,16)[0]; q=20; blocks=[]
    for i in range(nb):
        us,cs,fl=struct.unpack_from('>IIH',bi,q); q+=10; blocks.append((us,cs,fl))
    nc=struct.unpack_from('>i',bi,q)[0]; q+=4; nodes=[]
    for i in range(nc):
        o,s,fl=struct.unpack_from('>qqI',bi,q); q+=20; e=bi.index(b'\0',q); nm=bi[q:e].decode('latin1'); q=e+1
        nodes.append((o,s,fl,nm))
    pos=ha+cbi; raw=bytearray()
    for us,cs,fl in blocks:
        rb=d[pos:pos+cs]; pos+=cs
        raw += lz4.block.decompress(rb,uncompressed_size=us) if (fl&0x3f) in (2,3) else rb
    return dict(hdr=d[:hdr_end],size_off=size_off,cbi_off=cbi_off,hdr_end=hdr_end,flags=flags,nodes=nodes,raw=bytes(raw))

def build_unityfs(u,raw,nodes):
    BMAX=131072; blocks=[]; data=bytearray()
    for off in range(0,len(raw),BMAX):
        chunk=raw[off:off+BMAX]; comp=lz4.block.compress(chunk,store_size=False,mode='default'); data+=comp; blocks.append((len(chunk),len(comp),3))
    bi=bytearray(b'\0'*16); bi+=struct.pack('>i',len(blocks))
    for us,cs,fl in blocks: bi+=struct.pack('>IIH',us,cs,fl)
    bi+=struct.pack('>i',len(nodes))
    for o,s,fl,nm in nodes: bi+=struct.pack('>qqI',o,s,fl)+nm.encode()+b'\0'
    bic=lz4.block.compress(bytes(bi),store_size=False,mode='default')
    ha=(u['hdr_end']+15)//16*16; new_size=ha+len(bic)+len(data)
    hdr=bytearray(u['hdr']); struct.pack_into('>q',hdr,u['size_off'],new_size); struct.pack_into('>III',hdr,u['cbi_off'],len(bic),len(bi),(u['flags']&~0x3f&~0x80)|3)
    out=bytes(hdr)+b'\0'*(ha-u['hdr_end'])+bic+bytes(data); assert len(out)==new_size
    return out

def add_entries(src, out, mapping, base_pids):
    # mapping: new_pid -> base_pid whose data to share
    d=open(src,'rb').read(); u=read_unityfs(d)
    env=UnityPy.load(src); bun=list(env.files.values())[0]; sf=[f for f in bun.files.values() if hasattr(f,'objects')][0]
    fsz=sf.header.file_size; node_idx=None; node_off=0; node_sz=0
    for idx,(o,s,fl,nm) in enumerate(u['nodes']):
        if fl==4 and s==fsz: node_idx=idx; node_off=o; node_sz=s; break
    assert node_idx is not None, src
    sfdata=bytearray(u['raw'][node_off:node_off+node_sz])
    ms,fs,ver,do=struct.unpack_from('>IIII',sfdata,0); meta=sfdata[20:20+ms]
    entries=bytearray(); items=list(sf.objects.items())
    for pid,o in items: entries+=struct.pack('<qIIi',pid,o.byte_start-do,o.byte_size,o.type_id)
    entries_start=meta.find(bytes(entries)); assert entries_start>=0, src
    nobj=len(items); count_off=None
    for off in range(entries_start-8,entries_start-3):
        if off>=0 and struct.unpack_from('<i',meta,off)[0]==nobj: count_off=off
    assert count_off is not None
    pid_entry={pid:struct.unpack_from('<qIIi',meta,entries_start+i*20) for i,(pid,o) in enumerate(items)}
    new_entries=[pid_entry[p] for p in sf.objects]
    for newpid,bpid in mapping.items():
        assert newpid not in pid_entry, (newpid,src)
        _,rel,sz,tid=pid_entry[bpid]
        new_entries.append((newpid,rel,sz,tid))
    new_entries.sort(key=lambda x:x[0])
    new_meta=bytearray(meta); new_meta[count_off:count_off+4]=struct.pack('<i',len(new_entries))
    new_meta[entries_start:entries_start+nobj*20]=b''.join(struct.pack('<qIIi',*e) for e in new_entries)
    ms_new=len(new_meta); do_new=((20+ms_new+15)//16)*16; delta=do_new-do
    data_old=sfdata[do:]; sf_new=struct.pack('>IIII',ms_new,do_new+len(data_old),ver,do_new)+sfdata[16:20]+bytes(new_meta)+b'\0'*(do_new-(20+ms_new))+data_old
    raw_new=bytearray(u['raw'][:node_off])+sf_new+u['raw'][node_off+node_sz:]
    nodes_new=[]
    for o,s,fl,nm in u['nodes']:
        if o==node_off: o=node_off; s=len(sf_new); nodes_new.append((o,s,fl,nm))
        elif o>node_off: nodes_new.append((o+delta,s,fl,nm))
        else: nodes_new.append((o,s,fl,nm))
    # verify node offsets contiguous
    outb=build_unityfs(u,bytes(raw_new),nodes_new)
    open(out,'wb').write(outb)
    print('PATCH',src,'->',out,len(d),'->',len(outb),'added',len(mapping))

if __name__=='__main__':
    z=zipfile.ZipFile('/sdcard/Download/POKEMON_MOBILE_BDP_PKG/BDP_MOBILE_DATA.zip'); pref='com.bpdpkg/files/AssetAssistant/'
    def getbase(rel):
        p='base_cmp/'+rel.replace('/','_'); open(p,'wb').write(z.read(pref+rel)); return p
    # common_resources mappings (field -> base pid)
    src=getbase('Dpr/common_resources')
    add_entries(src,'patched_common_resources',{
        -1146237726840097481: -8111755649716633715, # snow
        -4904679455485068546: 8001715778984817977,  # snowNormal
        -2568865982661431469: -8667785253896525148, # CloudShadow
        7563425566631062940: -7340080733214102583,   # Reflection
    },None)
    # trainercard spriteatlas
    src=getbase('UIs/textures/trainercard')
    env=UnityPy.load(src)
    atlas=[o for o in env.objects if o.type.name=='SpriteAtlas'][0]
    add_entries(src,'patched_trainercard',{4940912618017839257: atlas.path_id},None)
    # minis
    src=getbase('UIs/textures_mass/pokemon_l/pm0006_00_00_00_l')
    env=UnityPy.load(src); sp=[o for o in env.objects if o.type.name=='Sprite'][0]
    add_entries(src,'patched_pm0006_l',{-2198387635529325517: sp.path_id},None)
    src=getbase('UIs/textures_mass/pokemon_l/pm0483_00_02_00_l')
    env=UnityPy.load(src); sp=[o for o in env.objects if o.type.name=='Sprite'][0]
    add_entries(src,'patched_pm0483_l',{2810072770970989381: sp.path_id},None)
