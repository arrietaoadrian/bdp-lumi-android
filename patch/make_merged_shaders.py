#!/usr/bin/env python3
import struct, lz4.block, UnityPy, collections, sys, os

BASE='restore_all/AssetAssistant/Dpr/shaders'
MOD='overlay_fixed/AssetAssistant/Dpr/shaders'
OUT=sys.argv[1] if len(sys.argv)>1 else 'merged_shaders'

def read_unityfs(path):
    d=open(path,'rb').read()
    assert d.startswith(b'UnityFS\0')
    p=8; ver=struct.unpack_from('>I',d,p)[0]; p+=4
    e=d.index(b'\0',p); v1=d[p:e]; p=e+1
    e=d.index(b'\0',p); v2=d[p:e]; p=e+1
    size_off=p; total=struct.unpack_from('>q',d,p)[0]; p+=8
    cbi_off=p; cbi,ubi,flags=struct.unpack_from('>III',d,p); p+=12
    hdr_end=p; ha=(p+15)//16*16
    assert not (flags & 0x80), 'blocksInfo at end unsupported'
    bi=lz4.block.decompress(d[ha:ha+cbi],uncompressed_size=ubi) if (flags&0x3f) in (2,3) else d[ha:ha+cbi]
    nb=struct.unpack_from('>i',bi,16)[0]; q=20; blocks=[]
    for i in range(nb):
        us,cs,fl=struct.unpack_from('>IIH',bi,q); q+=10; blocks.append((us,cs,fl))
    nc=struct.unpack_from('>i',bi,q)[0]; q+=4; nodes=[]
    for i in range(nc):
        o,s,fl=struct.unpack_from('>qqI',bi,q); q+=20; e=bi.index(b'\0',q); nm=bi[q:e].decode('latin1'); q=e+1
        nodes.append((o,s,fl,nm))
    assert q==len(bi), (q,len(bi))
    pos=ha+cbi; raw=bytearray()
    for us,cs,fl in blocks:
        rb=d[pos:pos+cs]; pos+=cs
        raw += lz4.block.decompress(rb,uncompressed_size=us) if (fl&0x3f) in (2,3) else rb
    assert pos==len(d)
    hdr=bytearray(d[:hdr_end])
    return hdr,size_off,cbi_off,hdr_end,flags,v1,v2,nodes,bytes(raw)

def build_unityfs(hdr,size_off,cbi_off,hdr_end,flags,v1,v2,nodes,raw):
    BMAX=131072
    blocks=[]; data=bytearray()
    for off in range(0,len(raw),BMAX):
        chunk=raw[off:off+BMAX]
        comp=lz4.block.compress(chunk,store_size=False,mode='default')
        data+=comp; blocks.append((len(chunk),len(comp),3))
    bi=bytearray(b'\0'*16)
    bi+=struct.pack('>i',len(blocks))
    for us,cs,fl in blocks: bi+=struct.pack('>IIH',us,cs,fl)
    bi+=struct.pack('>i',len(nodes))
    for o,s,fl,nm in nodes:
        bi+=struct.pack('>qqI',o,s,fl)+nm.encode()+b'\0'
    bic=lz4.block.compress(bytes(bi),store_size=False,mode='default')
    ha=(hdr_end+15)//16*16
    new_flags=(flags & ~0x3f & ~0x80)|3
    new_size=ha+len(bic)+len(data)
    h=bytearray(hdr)
    struct.pack_into('>q',h,size_off,new_size)
    struct.pack_into('>III',h,cbi_off,len(bic),len(bi),new_flags)
    out=bytes(h)+b'\0'*(ha-hdr_end)+bic+bytes(data)
    assert len(out)==new_size
    return out

def shader_names(path):
    env=UnityPy.load(path); out={}
    for o in env.objects:
        if o.type.name=='Shader':
            t=o.read_typetree(); out[o.path_id]=t.get('m_ParsedForm',{}).get('m_Name')
    return out

hdr,size_off,cbi_off,hdr_end,flags,v1,v2,nodes,raw=read_unityfs(BASE)
assert len(nodes)==1 and nodes[0][0]==0 and nodes[0][1]==len(raw), nodes
ms,fs,ver,do=struct.unpack_from('>IIII',raw,0)
assert ver==21 and do<=len(raw)
meta=raw[20:20+ms]
# find object table entries: first object pathID from UnityPy
env=UnityPy.load(BASE)
bun=list(env.files.values())[0]; sf=[f for f in bun.files.values() if hasattr(f,'objects')][0]
obj_items=list(sf.objects.items())
nobj=len(obj_items)
entries=bytearray()
for pid,o in obj_items:
    entries+=struct.pack('<qIIi',pid,o.byte_start-do,o.byte_size,o.type_id)
entries_start=meta.find(bytes(entries))
assert entries_start>0, 'entries not found'
# locate object count: value nobj in [entries_start-8, entries_start-4]
count_off=None
for off in range(entries_start-8, entries_start-3):
    if off>=0 and struct.unpack_from('<i',meta,off)[0]==nobj:
        count_off=off
assert count_off is not None, 'count not found'
print('object table: entries_start',entries_start,'count_off',count_off,'nobj',nobj,'data_offset',do,'meta_size',ms)
# parse original entries
orig=[]
for i in range(nobj):
    pid,rel,sz,tid=struct.unpack_from('<qIIi',meta,entries_start+i*20)
    orig.append((pid,rel,sz,tid))
# shader name maps
bnames=shader_names(BASE); mnames=shader_names(MOD)
print('base shaders',len(bnames),'mod shaders',len(mnames))
name_to_base={}
for pid,nm in bnames.items():
    name_to_base.setdefault(nm,[]).append(pid)
# also map base pid -> entry
pid_entry={e[0]:e for e in orig}
assert all(p in pid_entry for p in bnames), 'missing base pid entry'
new_entries=list(orig)
added=0; missing=[]
for mpid,mn in sorted(mnames.items(), key=lambda x: str(x[1])):
    cands=name_to_base.get(mn)
    if not cands:
        missing.append((mpid,mn)); continue
    # choose first base shader (UI/Custom duplicates all map to base UI/Custom)
    bpid=cands[0]
    be=pid_entry[bpid]
    new_entries.append((mpid, be[1], be[2], be[3]))
    added+=1
print('added',added,'missing',missing)
assert not missing
# check pid uniqueness
assert len(set(e[0] for e in new_entries))==len(new_entries)
new_entries.sort(key=lambda x: x[0])
new_table=bytearray()
for pid,rel,sz,tid in new_entries:
    new_table+=struct.pack('<qIIi',pid,rel,sz,tid)
new_meta=bytearray(meta)
# replace count and table (table is nobj*20 bytes; new table longer)
new_meta[count_off:count_off+4]=struct.pack('<i',len(new_entries))
new_meta[entries_start:entries_start+nobj*20]=bytes(new_table)
ms_new=len(new_meta)
do_new=((20+ms_new+15)//16)*16
data_old=raw[do:]
fs_new=do_new+len(data_old)
header=struct.pack('>IIII',ms_new,fs_new,ver,do_new)+raw[16:20]
raw_new=header+bytes(new_meta)+b'\0'*(do_new-(20+ms_new))+data_old
assert len(raw_new)==fs_new
print('raw',len(raw),'->',len(raw_new),'meta',ms,'->',ms_new,'do',do,'->',do_new)
# rebuild bundle with single node updated
nodes_new=[(0,len(raw_new),nodes[0][2],nodes[0][3])]
out=build_unityfs(hdr,size_off,cbi_off,hdr_end,flags,v1,v2,nodes_new,raw_new)
open(OUT,'wb').write(out)
print('wrote',OUT,len(out))
