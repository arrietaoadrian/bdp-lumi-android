#!/usr/bin/env python3
import sys,types,zipfile,struct,lz4.block,os,time,math
fm=types.ModuleType('fmod_toolkit'); fm.raw_to_wav=lambda *a,**k: {}; sys.modules['fmod_toolkit']=fm
import UnityPy
from PIL import Image
from UnityPy.export.Texture2DConverter import get_image_from_texture2d, image_to_texture2d
from add_obj_entries import build_unityfs

def read_unityfs(d):
    p=8; ver=struct.unpack_from('>I',d,p)[0]; p+=4
    e=d.index(b'\0',p); v1=d[p:e]; p=e+1; e=d.index(b'\0',p); v2=d[p:e]; p=e+1
    size_off=p; total=struct.unpack_from('>q',d,p)[0]; p+=8
    cbi_off=p; cbi,ubi,flags=struct.unpack_from('>III',d,p); p+=12
    hdr_end=p; ha=(p+15)//16*16; ctype=flags&0x3f; at_end=bool(flags&0x80)
    bi_off=(len(d)-cbi) if at_end else ha
    raw_bi=d[bi_off:bi_off+cbi]
    bi=lz4.block.decompress(raw_bi,uncompressed_size=ubi) if ctype in (2,3) else raw_bi
    nb=struct.unpack_from('>i',bi,16)[0]; q=20; blocks=[]
    for i in range(nb):
        us,cs,fl=struct.unpack_from('>IIH',bi,q); q+=10; blocks.append((us,cs,fl))
    nc=struct.unpack_from('>i',bi,q)[0]; q+=4; nodes=[]
    for i in range(nc):
        o,s,fl=struct.unpack_from('>qqI',bi,q); q+=20; e=bi.index(b'\0',q); nm=bi[q:e].decode('latin1'); q=e+1; nodes.append((o,s,fl,nm))
    pos=ha if at_end else (ha+cbi); raw=bytearray()
    for us,cs,fl in blocks:
        rb=d[pos:pos+cs]; pos+=cs
        bct=fl&0x3f
        raw += lz4.block.decompress(rb,uncompressed_size=us) if bct in (2,3) else rb
    return dict(hdr=d[:hdr_end],size_off=size_off,cbi_off=cbi_off,hdr_end=hdr_end,flags=flags,nodes=nodes,raw=bytes(raw))


L=zipfile.ZipFile('/sdcard/Download/POKEMON_MOBILE_BDP_PKG/Luminescent Platinum 2.2F BD-1-2-2F-1749583996.zip')
D=zipfile.ZipFile('/sdcard/Download/POKEMON_MOBILE_BDP_PKG/DS5 Replacements-65-1-1-1760708508.zip')

def load_env(data):
    return UnityPy.load(data)

def load_sprites(env):
    out={}
    for o in env.objects:
        if o.type.name=='Sprite':
            try: out[o.read().m_Name]=o
            except Exception as e: pass
    return out

def resolve_sprite(env, so):
    sp=so.read(); atlas=None
    if sp.m_SpriteAtlas:
        atlas=sp.m_SpriteAtlas.deref_parse_as_object()
    elif sp.m_AtlasTags:
        for o in env.objects:
            if o.type.name=='SpriteAtlas':
                at=o.read()
                if at.m_Name==sp.m_AtlasTags[0]: atlas=at; break
    if atlas:
        sad=next(v for k,v in atlas.m_RenderDataMap if k==sp.m_RenderDataKey)
        return sad, sad.texture.deref_parse_as_object()
    return sp.m_RD, sp.m_RD.texture.deref_parse_as_object()

def patch_bundle(src, dst, targets, source='LUMI', ds_rel=None):
    """targets: list of sprite names whose pixels come from DS5."""
    if source=='LATAM':
        data=open(src,'rb').read()
        rel=ds_rel
    else:
        z=L if source=='LUMI' else D
        rel=src
        n=[x for x in z.namelist() if x.endswith('AssetAssistant/'+rel)][0]
        data=z.read(n)
    if ds_rel is None: ds_rel=rel
    u=read_unityfs(data)
    env=load_env(data)
    # find serialized and resource nodes
    node_off=None
    for o,s,fl,nm in u['nodes']:
        if fl==4 and o+s<=len(u['raw']):
            node_off=o; node_sz=s; break
    assert node_off is not None
    # map texture pathid -> object
    tex_by_pid={o.path_id:o for o in env.objects if o.type.name=='Texture2D'}
    # ds5 sprite images
    dn=[x for x in D.namelist() if x.endswith('AssetAssistant/'+ds_rel)][0]
    denv=load_env(D.read(dn)); dspr=load_sprites(denv)
    dtex_by_pid={o.path_id:o for o in denv.objects if o.type.name=='Texture2D'}

    raw=bytearray(u['raw'])

    def patch_texture_bytes(o, t, new_imd):
        old_imd=bytes(t.get_image_data())
        assert len(new_imd)==len(old_imd), (t.m_Name,len(new_imd),len(old_imd))
        sd=getattr(t,'m_StreamData',None)
        if sd is not None and getattr(sd,'path',None):
            # streamed resource node (.resS)
            off=sd.offset; sz=sd.size
            assert sz==len(old_imd), (t.m_Name,sz,len(old_imd))
            res_node=None
            for no,ns,nfl,nm in u['nodes']:
                if nfl==0 and no<=off and off+sz<=no+ns:
                    res_node=no; break
            assert res_node is not None, ('no res node',t.m_Name,off,sz)
            abs_pos=res_node+off
            assert bytes(raw[abs_pos:abs_pos+sz])==old_imd, ('res mismatch',t.m_Name,abs_pos)
            raw[abs_pos:abs_pos+sz]=new_imd
            print(f'  patched stream {t.m_Name} len={sz} at {abs_pos}')
        else:
            raw_obj=bytes(o.get_raw_data()); idx=raw_obj.find(old_imd); assert idx>0, (t.m_Name,idx,len(raw_obj),len(old_imd))
            abs_pos=node_off + o.byte_start + idx
            assert bytes(raw[abs_pos:abs_pos+len(old_imd)])==old_imd, ('obj mismatch',t.m_Name,abs_pos)
            raw[abs_pos:abs_pos+len(old_imd)]=new_imd
            print(f'  patched embedded {t.m_Name} len={len(old_imd)} at {abs_pos}')

    atlas_patches={}  # tex_pid -> list of (rect,nm,dsimg)
    direct_patches={} # tex_pid -> nm
    for nm in targets:
        if nm not in dspr:
            print('  ! missing in DS5:',nm); continue
        lso=None
        for o in env.objects:
            if o.type.name=='Sprite':
                try:
                    if o.read().m_Name==nm: lso=o; break
                except: pass
        assert lso is not None, ('missing sprite in Lumi',nm)
        sad, ltex = resolve_sprite(env, lso)
        dsimg=dspr[nm].read().image.convert('RGBA')
        tex_pid=None
        if hasattr(ltex,'object_reader') and ltex.object_reader is not None:
            tex_pid=ltex.object_reader.path_id
        if tex_pid is None or tex_pid not in tex_by_pid:
            for pid,o in tex_by_pid.items():
                if o.read() is ltex: tex_pid=pid; break
        r=sad.textureRect
        w=round(r.width); h=round(r.height); x=round(r.x); y=round(r.y)
        sd=getattr(ltex,'m_StreamData',None)
        is_stream=bool(sd is not None and getattr(sd,'path',None))
        full=(ltex.m_Width==w and ltex.m_Height==h and x==0 and y==0)
        # Standalone/small textures -> copy whole texture from DS5; shared big atlases -> sprite rect composite
        standalone = is_stream or full
        if standalone:
            direct_patches[tex_pid]=nm
        else:
            atlas_patches.setdefault(tex_pid,[]).append(((x,y,w,h),nm,dsimg))
        print(f'  {nm}: tex={ltex.m_Name} pid={tex_pid} fmt={ltex.m_TextureFormat} {ltex.m_Width}x{ltex.m_Height} rect={(x,y,w,h)} dsimg={dsimg.size} {"DIRECT" if standalone else "ATLAS"}')

    # direct patches: copy full image data from DS5 texture of same sprite
    for tex_pid, nm in direct_patches.items():
        o=tex_by_pid[tex_pid]; t=o.read()
        dt=None
        for o2 in denv.objects:
            if o2.type.name=='Sprite':
                try:
                    if o2.read().m_Name==nm:
                        _,dt=resolve_sprite(denv,o2); break
                except: pass
        assert dt is not None
        assert (dt.m_Width,dt.m_Height,dt.m_TextureFormat)==(t.m_Width,t.m_Height,t.m_TextureFormat), (nm,dt.m_Width,dt.m_Height,dt.m_TextureFormat,t.m_TextureFormat)
        new_imd=bytes(dt.get_image_data())
        patch_texture_bytes(o,t,new_imd)

    # atlas patches
    for tex_pid, patches in atlas_patches.items():
        o=tex_by_pid[tex_pid]; t=o.read()
        t0=time.time()
        atlas=get_image_from_texture2d(t, False).convert('RGBA')
        print(f'  decoding atlas {t.m_Name} {t.m_Width}x{t.m_Height} fmt={t.m_TextureFormat} time={time.time()-t0:.1f}s')
        for (x,y,w,h),nm,dsimg in patches:
            assert dsimg.size==(w,h), (nm,dsimg.size,(w,h))
            icon=dsimg.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
            atlas.paste(icon,(x,y))
        t0=time.time()
        new_imd, encfmt=image_to_texture2d(atlas, t.m_TextureFormat, flip=False)
        print(f'  encoded {t.m_Name} -> {encfmt} len={len(new_imd)} time={time.time()-t0:.1f}s')
        patch_texture_bytes(o,t,new_imd)

    # patch SerializedFile target platform Switch(38) -> Android(13)
    for no, ns, nfl, nm in u['nodes']:
        if nfl != 4: continue
        try:
            ms, fs, ver, do = struct.unpack_from('>IIII', raw, no)
            endian = raw[no + 16]
            qq = no + 20
            ze = raw.index(b'\0', qq, min(len(raw), qq + 64))
            tp_off = ze + 1
            fmt = '<i' if endian == 0 else '>i'
            tp = struct.unpack_from(fmt, raw, tp_off)[0]
            if tp == 38:
                struct.pack_into(fmt, raw, tp_off, 13)
                print(f'  patched target platform 38->13 node={no}')
        except Exception as e:
            print('  platform patch warn', e)
    outb=build_unityfs(u, bytes(raw), u['nodes'])
    open(dst,'wb').write(outb)
    print('WROTE',dst,len(data),'->',len(outb))

if __name__=='__main__':
    os.makedirs('merged_ui',exist_ok=True)
    # sharedui
    share_icons=['btl_pl_ico_keyguide_01_01','btl_pl_ico_keyguide_01_02']+[f'cmn_ico_txt_keyguide_01_{i:02d}' for i in range(1,8)]+['cmn_pl_keyguide_01']
    patch_bundle('UIs/shareduiassets/sharedui','merged_ui/sharedui',share_icons,'LUMI')
    # uiresidentwindow
    patch_bundle('UIs/ui/uiresidentwindow','merged_ui/uiresidentwindow',['cup_ico_subguide_01_01','pkc_btn_plus_01_line','bag_wd_pofin_list_01'],'LUMI')
    # pokemon
    patch_bundle('UIs/textures/pokemon','merged_ui/pokemon',['sum_pl_txt_subguide_01','sum_pl_Abtn_look_01'],'LUMI')
    # field tips
    patch_bundle('UIs/textures/field/tips','merged_ui/tips',['fld_key_tips_01'],'LUMI')
    # zukan LATAM source path
    patch_bundle('latam_cmp/zukan','merged_ui/zukan',['dex_key_moving_repeat_01'],'LATAM','UIs/textures/zukan')
