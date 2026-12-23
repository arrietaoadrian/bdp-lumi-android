#!/usr/bin/env python3
import UnityPy,zipfile,collections,struct,lz4.block,json,os
from add_obj_entries import add_entries
z=zipfile.ZipFile('/sdcard/Download/POKEMON_MOBILE_BDP_PKG/BDP_MOBILE_DATA.zip'); pref='com.bpdpkg/files/AssetAssistant/'
def cab_of(d):
    p=8+4; e=d.index(b'\0',p); p=e+1; e=d.index(b'\0',p); p=e+1; p+=8
    cbi,ubi,flags=struct.unpack_from('>III',d,p); p+=12; ha=(p+15)//16*16
    bi=lz4.block.decompress(d[ha:ha+cbi],uncompressed_size=ubi) if (flags&0x3f) in (2,3) else d[ha:ha+cbi]
    nb=struct.unpack_from('>i',bi,16)[0]; q=20+10*nb; nc=struct.unpack_from('>i',bi,q)[0]; q+=4; out=[]
    for i in range(nc):
        o,s,fl=struct.unpack_from('>qqI',bi,q); q+=20; e=bi.index(b'\0',q); c=bi[q:e].decode(); q=e+1
        if c.startswith('CAB-'): out.append(c)
    return out[0]
targets=['UIs/textures/setting','UIs/textures/report','UIs/textures/map']
rel2cab={rel:cab_of(z.read(pref+rel)) for rel in targets}
def analyze(data):
    env=UnityPy.load(data)
    bun=list(env.files.values())[0]; sf=[f for f in bun.files.values() if hasattr(f,'objects')][0]
    ex=[str(x.path) for x in sf.externals]
    fid2rel={}
    for i,e in enumerate(ex):
        for rel,c in rel2cab.items():
            if c in e: fid2rel[i+1]=rel
    go={}; trs={}
    for o in env.objects:
        if o.type.name=='GameObject':
            try: go[o.path_id]=o.read_typetree().get('m_Name')
            except: pass
        elif o.type.name in ('Transform','RectTransform'):
            try:
                t=o.read_typetree(); trs[o.path_id]=(t.get('m_GameObject',{}).get('m_PathID'), t.get('m_Father',{}).get('m_PathID'))
            except: pass
    go2tr={g:t for t,(g,p) in trs.items() if g}
    def fullpath(gid):
        t=go2tr.get(gid); parts=[]
        for _ in range(30):
            if not t: break
            g,p=trs[t]; parts.append(go.get(g,'')); t=p
        return '/'.join(reversed(parts))
    out=collections.defaultdict(set)
    for o in env.objects:
        if o.type.name!='MonoBehaviour': continue
        try: t=o.read_typetree()
        except Exception: continue
        g=t.get('m_GameObject',{}).get('m_PathID'); fp=fullpath(g)
        def walk(x,path=''):
            if isinstance(x,dict):
                if 'm_FileID' in x and 'm_PathID' in x and x['m_FileID'] in fid2rel:
                    out[(fid2rel[x['m_FileID']],fp,path)].add(x['m_PathID'])
                else:
                    for k,v in x.items(): walk(v,path+'/'+k)
            elif isinstance(x,list):
                for v in x: walk(v,path+'[]')
        walk(t)
    return out
base=analyze(z.read(pref+'UIs/ui/uiresidentwindow'))
mod=analyze(open('overlay_fixed/AssetAssistant/UIs/ui/uiresidentwindow','rb').read())
all_mappings={}
for rel in targets:
    mp={}
    changed=True
    keys=[k for k in base if k in mod and k[0]==rel]
    bsets={k:set(base[k]) for k in keys}; msets={k:set(mod[k]) for k in keys}
    while changed:
        changed=False
        for k in keys:
            bs=bsets[k]; ms=msets[k]
            # remove already mapped pids
            bs2={p for p in bs if p not in mp.values()}
            ms2={p for p in ms if p not in mp}
            if len(ms2)==1 and len(bs2)==1:
                m=next(iter(ms2)); b=next(iter(bs2)); mp[m]=b; changed=True
    allmod=set().union(*[mod[k] for k in keys])
    allbase=set().union(*[base[k] for k in keys])
    missing=allmod-set(mp.keys())
    print(rel,'keys',len(keys),'mod refs',len(allmod),'mapped',len(mp),'missing',missing)
    if missing:
        # try direct single-size difference across whole sets
        rem_base=allbase-set(mp.values())
        print(' rem_base',rem_base)
    all_mappings[rel]=mp
json.dump({k:{str(a):b for a,b in v.items()} for k,v in all_mappings.items()},open('ui_sprite_mapping.json','w'))
# patch bundles
for rel,mp in all_mappings.items():
    src='base_cmp/ui_'+rel.replace('/','_'); open(src,'wb').write(z.read(pref+rel))
    out='patched_ui_'+rel.split('/')[-1]
    add_entries(src,out,mp,None)
    env=UnityPy.load(out)
    ok=all(any(o.path_id==np for o in env.objects) for np in mp)
    print(' verify',out,'objs',len(env.objects),'all new present',ok)
