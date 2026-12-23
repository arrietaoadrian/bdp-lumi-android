#!/usr/bin/env python3
import zipfile, shutil, sys, os
SRC='/sdcard/Download/POKEMON_MOBILE_BDP_PKG/bpdpkg1.1.apk'
DST=sys.argv[1]
repl={
 'AndroidManifest.xml': open('AndroidManifest_bt.xml','rb').read(),
 'lib/arm64-v8a/libil2cpp.so': open('libil2cpp_final.so','rb').read(),
}
new={
 'classes2.dex': open('ds4build/classes2.dex','rb').read(),
 'lib/arm64-v8a/libbpdpkgds4.so': open('ds4build/libbpdpkgds4.so','rb').read(),
}
movroot='overlay_movies'
if os.path.isdir(movroot):
    for root,dirs,files in os.walk(movroot):
        for f in files:
            p=os.path.join(root,f)
            rel=os.path.relpath(p,movroot)
            repl[rel]=open(p,'rb').read()
zin=zipfile.ZipFile(SRC)
zout=zipfile.ZipFile(DST,'w',allowZip64=True)
seen=set()
for info in zin.infolist():
    zi=zipfile.ZipInfo(info.filename, date_time=info.date_time)
    zi.compress_type=info.compress_type
    zi.external_attr=info.external_attr; zi.internal_attr=info.internal_attr; zi.create_system=info.create_system
    if info.filename in repl:
        data=repl[info.filename]
        zi.compress_type=zipfile.ZIP_STORED if info.filename.startswith('assets/Movie/') else zipfile.ZIP_DEFLATED
        zout.writestr(zi,data)
        seen.add(info.filename)
        print('REPLACED',info.filename,len(data),flush=True)
    else:
        with zin.open(info) as src, zout.open(zi,'w') as dst:
            shutil.copyfileobj(src,dst,1024*1024)
for name,data in list(repl.items())+list(new.items()):
    if name in seen: continue
    zi=zipfile.ZipInfo(name); zi.compress_type=zipfile.ZIP_DEFLATED
    zout.writestr(zi,data); print('ADDED',name,len(data),flush=True)
zout.close(); zin.close()
print('OK',DST,os.path.getsize(DST))
