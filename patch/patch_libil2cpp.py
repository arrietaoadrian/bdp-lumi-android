#!/usr/bin/env python3
import struct, shutil, subprocess, re, sys

SRC='libil2cpp.so'
DST='libil2cpp_patched.so'
HELF='hook6.elf'

def elf_sections(path):
    d=open(path,'rb').read()
    shoff=struct.unpack_from('<Q',d,0x28)[0]
    shentsize=struct.unpack_from('<H',d,0x3a)[0]
    shnum=struct.unpack_from('<H',d,0x3c)[0]
    shstrndx=struct.unpack_from('<H',d,0x3e)[0]
    secs=[]
    for i in range(shnum):
        o=shoff+i*shentsize
        name,typ,flags,addr,off,size,link,info,align,entsize=struct.unpack_from('<IIQQQQIIQQ',d,o)
        secs.append(dict(i=i,nameoff=name,typ=typ,flags=flags,addr=addr,off=off,size=size,align=align,hdr_off=o))
    shstr=secs[shstrndx]
    strtab=d[shstr['off']:shstr['off']+shstr['size']]
    for s in secs:
        e=strtab.find(b'\0',s['nameoff'])
        s['name']=strtab[s['nameoff']:e].decode('latin1')
    return d,secs

def read_sec(path,name):
    d,secs=elf_sections(path)
    s=[x for x in secs if x['name']==name][0]
    return d[s['off']:s['off']+s['size']]

def syms(path):
    out=subprocess.check_output(['llvm-nm','-n',path]).decode()
    res={}
    for line in out.splitlines():
        parts=line.split()
        if len(parts)==3:
            res[parts[2]]=int(parts[0],16)
    return res

def enc_adrp(rd, pc, target):
    pc_page=pc & ~0xfff; tgt_page=target & ~0xfff
    delta=(tgt_page-pc_page)>>12
    immlo=delta & 3; immhi=(delta>>2)&0x7ffff
    return 0x90000000 | (immlo<<29) | (immhi<<5) | rd

def enc_add(rd, rn, imm12):
    return 0x91000000 | ((imm12 & 0xfff)<<10) | (rn<<5) | rd

def enc_br(rn):
    return 0xd61f0000 | (rn<<5)

def enc_b(pc, target):
    delta=(target-pc)>>2
    assert -(1<<25) <= delta < (1<<25), (hex(pc),hex(target),delta)
    return 0x14000000 | (delta & 0x03ffffff)

def branch16(pc, target):
    # 3 instructions: adrp x16, target_page; add x16,x16,lo12; br x16
    return struct.pack('<III', enc_adrp(16,pc,target), enc_add(16,16,target&0xfff), enc_br(16))

d=bytearray(open(SRC,'rb').read())
syms_h=syms(HELF)
hook_send=syms_h['hook_sendvalue']; hook_sample=syms_h['hook_sample']; hook_init=syms_h['hook_init']
hook_apply=syms_h['hook_apply']; hook_ui=syms_h['hook_ui']
hook_reqab=syms_h['hook_reqab']; hook_appab=syms_h['hook_appab']; hook_reqasset=syms_h['hook_reqasset']; hook_appasset=syms_h['hook_appasset']
hook_kw=syms_h['hook_kw']; hook_fcsetup=syms_h['hook_fcsetup']; hook_evcheck=syms_h['hook_evcheck']
tramp_sv=syms_h['tramp_sv']; tramp_sample=syms_h['tramp_sample']; tramp_init=syms_h['tramp_init']
tramp_apply=syms_h['tramp_apply']; tramp_ui=syms_h['tramp_ui']
tramp_reqab=syms_h['tramp_reqab']; tramp_appab=syms_h['tramp_appab']; tramp_reqasset=syms_h['tramp_reqasset']; tramp_appasset=syms_h['tramp_appasset']
tramp_kw=syms_h['tramp_kw']; tramp_fcsetup=syms_h['tramp_fcsetup']; tramp_evcheck=syms_h['tramp_evcheck']
print('hooks',hex(hook_send),hex(hook_sample),hex(hook_init),hex(hook_apply),hex(hook_ui))
print('tramps',hex(tramp_sv),hex(tramp_sample),hex(tramp_init),hex(tramp_apply),hex(tramp_ui))

# copy sections from hook.elf
for sname, vaddr, maxsize in [('.text',0x2339a34,0x233aa1a-0x2339a34),('.cave2'.replace('.cave2','.text2'),0x12c28bc,0x12c38b1-0x12c28bc),('.rodata',0x14ae250,0x14af245-0x14ae250),('.text3',0x2559528,0x10000)]:
    data=read_sec(HELF,sname)
    print('copy',sname,len(data),hex(vaddr),'max',maxsize)
    assert len(data)<=maxsize
    d[vaddr:vaddr+len(data)]=data

# trampolines: 3 original instructions + b back
for tramp, orig, name in [(tramp_sv,0x13a4f78,'send'),(tramp_sample,0x18ec934,'sample'),(tramp_init,0x18eb584,'init'),(tramp_apply,0x14b82e4,'apply'),(tramp_ui,0x16b8e24,'ui'),(tramp_reqab,0x1a76698,'reqab'),(tramp_appab,0x1a73d30,'appab'),(tramp_reqasset,0x1a76874,'reqasset'),(tramp_appasset,0x1a769f4,'appasset'),(tramp_kw,0x1a7d6c4,'kw'),(tramp_fcsetup,0x119c654,'fcsetup'),(tramp_evcheck,0xef25a8,'evcheck')]:
    orig12=bytes(d[orig:orig+12])
    br=struct.pack('<I', enc_b(tramp+12, orig+12))
    tr=orig12+br
    print('tramp',name,hex(tramp),'orig',orig12.hex(),'br',br.hex())
    d[tramp:tramp+16]=tr

# patch original function entries
for orig, target, name in [(0x13a4f78,hook_send,'send'),(0x18ec934,hook_sample,'sample'),(0x18eb584,hook_init,'init'),(0x14b82e4,hook_apply,'apply'),(0x16b8e24,hook_ui,'ui'),(0x1a76698,hook_reqab,'reqab'),(0x1a73d30,hook_appab,'appab'),(0x1a76874,hook_reqasset,'reqasset'),(0x1a769f4,hook_appasset,'appasset'),(0x1a7d6c4,hook_kw,'kw'),(0x119c654,hook_fcsetup,'fcsetup'),(0xef25a8,hook_evcheck,'evcheck')]:
    old=d[orig:orig+12]
    new=branch16(orig,target)
    print('patch',name,hex(orig),old.hex(),'->',new.hex())
    d[orig:orig+12]=new

# extend .bss section and RW LOAD memsz to cover hook bss at 0x344da10 size 0x118
bss_start=0x344da10
_, secs_h = elf_sections(HELF)
bss_sec = [x for x in secs_h if x['name']=='.bss'][0]
assert bss_sec['addr']==bss_start, hex(bss_sec['addr'])
bss_size=bss_sec['size']
print('hook bss size',hex(bss_size))
# program headers
phoff=struct.unpack_from('<Q',d,0x20)[0]
phentsize=struct.unpack_from('<H',d,0x36)[0]
phnum=struct.unpack_from('<H',d,0x38)[0]
for i in range(phnum):
    o=phoff+i*phentsize
    p_type,p_flags=struct.unpack_from('<II',d,o)
    p_offset,p_vaddr,p_paddr,p_filesz,p_memsz,p_align=struct.unpack_from('<QQQQQQ',d,o+8)
    if p_type==1 and (p_flags&2):
        print('RW LOAD',i,'memsz',hex(p_memsz),'vaddr',hex(p_vaddr),'filesz',hex(p_filesz))
        end=p_vaddr+p_memsz
        assert bss_start>=end-0x10, (hex(end),hex(bss_start))
        need=(bss_start+bss_size)-end
        newmemsz=p_memsz+need+0x1000
        struct.pack_into('<Q',d,o+40,newmemsz)
        print(' extended memsz to',hex(newmemsz),'new end',hex(p_vaddr+newmemsz))

# section headers: extend .bss
shoff=struct.unpack_from('<Q',d,0x28)[0]; shentsize=struct.unpack_from('<H',d,0x3a)[0]; shnum=struct.unpack_from('<H',d,0x3c)[0]; shstrndx=struct.unpack_from('<H',d,0x3e)[0]
shstr_off=struct.unpack_from('<Q',d,shoff+shstrndx*shentsize+0x18)[0]
for i in range(shnum):
    o=shoff+i*shentsize
    nameoff,typ=struct.unpack_from('<II',d,o)
    addr,off,size=struct.unpack_from('<QQQ',d,o+0x10)
    e=d.find(b'\0',shstr_off+nameoff)
    nm=d[shstr_off+nameoff:e].decode('latin1')
    if nm=='.bss':
        print('.bss old addr',hex(addr),'size',hex(size),'end',hex(addr+size))
        assert addr+size==bss_start, (hex(addr+size),hex(bss_start))
        struct.pack_into('<Q',d,o+0x20,size+bss_size)
        print('.bss extended to',hex(size+bss_size))

open(DST,'wb').write(d)
print('written',DST,len(d))
