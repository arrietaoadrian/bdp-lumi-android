#!/usr/bin/env python3
import struct, subprocess
SRC='libil2cpp.so'; DST='libil2cpp_final.so'; HELF='hook_final.elf'
def elf_sections(path):
    d=open(path,'rb').read()
    shoff=struct.unpack_from('<Q',d,0x28)[0]; shentsize=struct.unpack_from('<H',d,0x3a)[0]; shnum=struct.unpack_from('<H',d,0x3c)[0]; shstrndx=struct.unpack_from('<H',d,0x3e)[0]
    secs=[]
    for i in range(shnum):
        o=shoff+i*shentsize
        name,typ,flags,addr,off,size,link,info,align,entsize=struct.unpack_from('<IIQQQQIIQQ',d,o)
        secs.append(dict(i=i,nameoff=name,typ=typ,flags=flags,addr=addr,off=off,size=size,align=align,hdr_off=o))
    shstr=secs[shstrndx]; strtab=d[shstr['off']:shstr['off']+shstr['size']]
    for s in secs:
        e=strtab.find(b'\0',s['nameoff']); s['name']=strtab[s['nameoff']:e].decode('latin1')
    return d,secs
def read_sec(path,name):
    d,secs=elf_sections(path); s=[x for x in secs if x['name']==name][0]
    return d[s['off']:s['off']+s['size']]
def syms(path):
    out=subprocess.check_output(['llvm-nm','-n',path]).decode(); res={}
    for line in out.splitlines():
        p=line.split()
        if len(p)==3: res[p[2]]=int(p[0],16)
    return res
def enc_adrp(rd,pc,target):
    delta=((target&~0xfff)-(pc&~0xfff))>>12
    return 0x90000000|((delta&3)<<29)|(((delta>>2)&0x7ffff)<<5)|rd
def enc_add(rd,rn,imm12): return 0x91000000|((imm12&0xfff)<<10)|(rn<<5)|rd
def enc_br(rn): return 0xd61f0000|(rn<<5)
def enc_b(pc,target):
    delta=(target-pc)>>2; assert -(1<<25)<=delta<(1<<25)
    return 0x14000000|(delta&0x03ffffff)
def enc_bl(pc,target):
    delta=(target-pc)>>2; assert -(1<<25)<=delta<(1<<25)
    return 0x94000000|(delta&0x03ffffff)
def branch16(pc,target): return struct.pack('<III',enc_adrp(16,pc,target),enc_add(16,16,target&0xfff),enc_br(16))
d=bytearray(open(SRC,'rb').read()); sh=syms(HELF)
for sname,vaddr,maxsize in [('.text',0x2339a34,0x233aa1a-0x2339a34),('.text2',0x12c28bc,0x12c38b1-0x12c28bc),('.text5',0xef455c,0xfa4),('.text4',0x100c22c,0x100d220-0x100c22c),('.text3',0x1561d14,0x1562d09-0x1561d14),('.rodata',0x14ae250,0x14af245-0x14ae250),('.cave6',0xf39408,4084),('.cave7',0xf5ed34,4076),('.cave8',0xfdd20c,4076),('.cave9',0x101baa0,4084),('.cave10',0x10514c8,4084),('.cave11',0x1088bd4,4084)]:
    data=read_sec(HELF,sname); assert len(data)<=maxsize,(sname,len(data),maxsize)
    print('copy',sname,len(data),hex(vaddr)); d[vaddr:vaddr+len(data)]=data
tramps=[('tramp_sv',0x13a4f78),('tramp_sample',0x18ec934),('tramp_init',0x18eb584),('tramp_apply',0x14b82e4),('tramp_ui',0x16b8e24),('tramp_cmd',0xeb7d74),('tramp_subitem',0x12b670c),('tramp_ctxsel',0x118fa64),('tramp_namedone',0x11732a8),('tramp_b11',0x1229e3c),('tramp_setenc',0x117a2e4),('tramp_checkfield',0x11ae8ac),('tramp_usefield',0x11aee4c),('tramp_canspray',0x1100e50),('tramp_isusespray',0x12b7990),('tramp_initspec',0x1818ee0),('tramp_collect',0x18103dc),('tramp_lastproc',0x1178814),('tramp_getform',0x11ac818),('tramp_psa_setup',0x14e7d38),('tramp_psw_setup',0x1187148),('tramp_wm_setup',0x10a902c),('tramp_box_setup',0x1338840),('tramp_bagreload',0x129ecd8),('tramp_prepara',0x14b04fc),('tramp_setuptrainer',0xe9b3ac),('tramp_ugcreate',0x10f604c),('tramp_ugpokedata',0x140c460),('tramp_resetscript',0xf3aaa0),('tramp_escape',0x193bb08),('tramp_bonk',0x10c9e54),('tramp_surfend',0x10d54a0),('tramp_runaway',0xf4fee0),('tramp_pa_execute',0x1974154),('tramp_swarmzone',0x1013554),('tramp_onevententer',0xeaae10),('tramp_fe_awake',0x11a0da4)]
for name,orig in tramps:
    tr=sh[name]; orig12=bytes(d[orig:orig+12]); br=struct.pack('<I',enc_b(tr+12,orig+12)); d[tr:tr+16]=orig12+br
    print('tramp',name,hex(tr),'orig',hex(orig))
patches=[(0x13a4f78,'hook_sendvalue'),(0x18ec934,'hook_sample'),(0x18eb584,'hook_init'),(0x14b82e4,'hook_apply'),(0x16b8e24,'hook_ui'),(0xeb7d74,'hook_run_evcmd'),(0x12b670c,'hook_subitem'),(0x118fa64,'mnu_select_hook'),(0x11732a8,'mnu_name_done_hook'),(0x1229e3c,'mnu_inc_b11'),(0x117a2e4,'mnu_inc_setenc'),(0x11ae8ac,'mnu_inc_checkfield'),(0x11aee4c,'mnu_inc_usefield'),(0x1100e50,'mnu_inc_canspray'),(0x12b7990,'mnu_inc_isusespray'),(0x1818ee0,'mnu_inc_initspec'),(0x18103dc,'mnu_inc_collect'),(0x1178814,'mnu_inc_lastproc'),(0x11ac818,'mnu_inc_getform'),(0x1339c38,'mnu_inc_judge'),(0x14e8698,'mnu_inc_psa_select'),(0x14e8a70,'mnu_inc_psa_update'),(0x14e7d38,'mnu_inc_psa_setup'),(0x1187148,'mnu_inc_psw_setup'),(0x10a902c,'mnu_inc_wm_setup'),(0x1338840,'mnu_inc_box_setup'),(0x129ecd8,'mnu_inc_bagreload'),(0xe9d134,'mnu_inc_pickup'),(0x14b04fc,'mnu_inc_prepara'),(0xe9b3ac,'mnu_inc_setuptrainer'),(0x11da264,'mnu_inc_uniqueid'),(0x10f604c,'mnu_inc_ug_create'),(0x140c460,'mnu_inc_ug_pokedata'),(0xf3aaa0,'mnu_inc_resetscript'),(0x17afb88,'mnu_inc_isescape'),(0x17b0058,'mnu_inc_escapemode'),(0x17b009c,'mnu_inc_canuseesc'),(0x18ae564,'mnu_inc_section_canuseesc'),(0x193bb08,'mnu_inc_escape'),(0xe9a768,'mnu_inc_wildheld'),(0x10c9e54,'mnu_inc_bonk'),(0x1c10340,'mnu_inc_strangeball'),(0x10d54a0,'mnu_inc_surfend'),(0x1379dd0,'mnu_inc_contest_pred'),(0x1112244,'mnu_inc_ironfist'),(0x112c56c,'mnu_inc_megalauncher'),(0x112c7d4,'mnu_inc_galewings'),(0xf4fee0,'mnu_inc_runaway'),(0x1974154,'mnu_inc_pa_execute'),(0xfa6480,'mnu_inc_dorobou'),(0x146e3dc,'mnu_inc_dorobou_check'),(0x1013554,'mnu_inc_swarmzone'),(0xeaae10,'mnu_inc_onevententer'),(0x11a0da4,'mnu_inc_fe_awake')]
for orig,name in patches:
    target=sh[name]; new=branch16(orig,target); print('patch',name,hex(orig),'->',hex(target)); d[orig:orig+12]=new
# Menu contextual: sustituir el List<ContextMenuItem.Param>.Add final (Cancel) por mnu_add_stub
d[0x118e58c:0x118e590]=struct.pack('<I', enc_bl(0x118e58c, sh['mnu_add_stub']))
print('patch mnu_add_stub 0x118e58c ->', hex(sh['mnu_add_stub']))
# Incienso: get_DoubleSlot() devuelve WK_INCENSE_SLOT (1..5); la funcion original
# es solo "mov w0,wzr; ret" (8 bytes), se sustituye entera por b mnu_inc_doubleslot + nop
assert d[0x1570050:0x1570058] == bytes.fromhex('e0031f2ac0035fd6'), d[0x1570050:0x1570058].hex()
d[0x1570050:0x1570058] = struct.pack('<II', enc_b(0x1570050, sh['mnu_inc_doubleslot']), 0xd503201f)
print('patch get_DoubleSlot 0x1570050 ->', hex(sh['mnu_inc_doubleslot']))
# Catch Rate Fix (Luminescent): NeedReduleHighLevelCaptureRate() siempre false
assert d[0x17af9d8:0x17af9dc] == bytes.fromhex('080840f9'), d[0x17af9d8:0x17af9dc].hex()
d[0x17af9d8:0x17af9e0] = struct.pack('<II', 0x52800000, 0xd65f03c0)  # mov w0, wzr ; ret
print('patch catch_rate_fix 0x17af9d8')
# Disabled Time Travel Penalty (Luminescent): SystemTimeWork.IsPenalty() siempre false
assert d[0x1860a0c:0x1860a14] == bytes.fromhex('ff4302d1f33b00f9'), d[0x1860a0c:0x1860a14].hex()
d[0x1860a0c:0x1860a14] = bytes.fromhex('00008052c0035fd6')
print('patch time_travel_penalty 0x1860a0c')
# Quitar blur/DoF en campo: EnvironmentController.OnUpdate escribe siempre 0 en
# SmartPoint.Rendering.DepthOfField.blurry (en vez del campo _Blurry del componente).
assert d[0x114805c:0x1148060] == bytes.fromhex('133900b9'), d[0x114805c:0x1148060].hex()
d[0x114805c:0x1148060] = struct.pack('<I', 0xb900391f)  # str wzr, [x8, #0x38]
print('patch dof_blurry_zero 0x114805c')
# Desactiva DepthOfField.Update (solo escribe el vector global FOCAL_COEFF del shader DOF):
# ret inmediato => el global queda a cero y el shader no desenfoca; Build sigue copiando el frame.
assert d[0x185c230:0x185c234] == bytes.fromhex('ffc301d1'), d[0x185c230:0x185c238].hex()
d[0x185c230:0x185c234] = struct.pack('<I', 0xd65f03c0)
print('patch dof_update_ret 0x185c230')
# Llamada de doble encuentro (segundo Pokemon): usar GetFormNo alto (form en bits 16..31)
assert struct.unpack_from('<I', d, 0x11abf68)[0] == enc_bl(0x11abf68, 0x11ac818)
struct.pack_into('<I', d, 0x11abf68, enc_bl(0x11abf68, sh['mnu_inc_getform_hi']))
print('patch getform_hi_call 0x11abf68')
# Hidden Power UI: redirigir llamadas UI de WazaDataSystem.GetType a wrapper con contexto
for pc in (0x10a9878, 0x1187228, 0x1188cb0, 0x1339694):
    assert struct.unpack_from('<I', d, pc)[0] == enc_bl(pc, 0x1819af4), hex(pc)
    struct.pack_into('<I', d, pc, enc_bl(pc, sh['mnu_inc_gettype_ui']))
print('patch hidden_power_ui 4 callsites')
# UG forms: UgMainProc.CheckFormNo siempre true
assert d[0x140d138:0x140d140] == bytes.fromhex('f70f1cf8f65701a9'), d[0x140d138:0x140d140].hex()
d[0x140d138:0x140d140] = bytes.fromhex('20008052c0035fd6')
print('patch ug_checkformno 0x140d138')
# UG forms: en CreatePokemonParam_by_Tokusei, sustituir str w21,[x20,#0x38] por salto al stub
# que guarda monsno (bajo 16) y formno (alto 16) en InitialSpec antes de crear el PokemonParam.
assert d[0x10f622c:0x10f6230] == bytes.fromhex('953a00b9'), d[0x10f622c:0x10f6230].hex()
d[0x10f622c:0x10f6230] = struct.pack('<I', enc_b(0x10f622c, sh['mnu_inc_ugstub']))
print('patch ug_form_stub 0x10f622c ->', hex(sh['mnu_inc_ugstub']))
# Turn counter: redirigir llamada a LeavenOnErrorCoroutine en BattleProc.FinalizeCoroutine
assert struct.unpack_from('<I', d, 0x1037010)[0] == enc_bl(0x1037010, 0x17ab8e8)
struct.pack_into('<I', d, 0x1037010, enc_bl(0x1037010, sh['mnu_inc_leaven']))
print('patch turn_counter 0x1037010')
# Contest NPC Forms: monsNo = npcData.npcLevel & 0xffff (ldrh +0x2c en vez de +0x14)
assert struct.unpack_from('<I', d, 0x1376370)[0] == 0x79402908
struct.pack_into('<I', d, 0x1376370, 0x79405908)
# y wrapper de SetPlayerCommonParam para fijar formNo/isRare/rareType desde los campos empaquetados
assert struct.unpack_from('<I', d, 0x13765f0)[0] == enc_bl(0x13765f0, 0x1376954)
struct.pack_into('<I', d, 0x13765f0, enc_bl(0x13765f0, sh['mnu_inc_setcommonparam']))
print('patch contest_npc_forms')
# Battle handlers: ampliar tabla Handler.Tokusei de 241 a 242 entradas y registrar Sharpness
assert struct.unpack_from('<I', d, 0x113285c)[0] == 0x52801e21
struct.pack_into('<I', d, 0x113285c, 0x52801ec1)
assert struct.unpack_from('<I', d, 0x1132864)[0] == enc_bl(0x1132864, 0xd61a60)
struct.pack_into('<I', d, 0x1132864, enc_bl(0x1132864, sh['mnu_inc_tokusei_newarray']))
print('patch battle_handlers tokusei array + sharpness')
# Especies nuevas (>493, p.ej. Kleavor 900): ampliar los limites de PersonalSystem a 1025
for pc, old, new in [
    (0x1c11840, 0x7107b41f, 0x7110041f), # GetMonsLabel: cmp w0,#0x1ed
    (0x1c118f4, 0x52803da8, 0x52808028), # GetMonsName: mov w8,#0x1ed
    (0x1c11a00, 0x52803da8, 0x52808028), # GetMonsName: mov w8,#0x1ed
    (0x1c11c28, 0x7107b67f, 0x7110047f), # GetDataID: cmp w19,#0x1ed
    (0x1c131e8, 0x7107b67f, 0x7110047f), # GetDataID_AddPersonal: cmp w19,#0x1ed
]:
    assert struct.unpack_from('<I', d, pc)[0] == old, hex(pc)
    struct.pack_into('<I', d, pc, new)
print('patch species_limit_1025')
# Move handlers: ampliar tabla Handler.Waza de 310 a 318 entradas (Return, Frustration, Sonic Boom,
# Dragon Rage, Psywave, Spider Web, Silver Wind, Ominous Wind)
assert struct.unpack_from('<I', d, 0xfc6e94)[0] == 0x528026c1
struct.pack_into('<I', d, 0xfc6e94, 0x52802ba1)
assert struct.unpack_from('<I', d, 0xfc6e9c)[0] == enc_bl(0xfc6e9c, 0xd61a60)
struct.pack_into('<I', d, 0xfc6e9c, enc_bl(0xfc6e9c, sh['mnu_inc_waza_newarray']))
# Pursuit: EventLauncher.Event_WazaExecuteStart sets OIUTI_INTERRUPT_FLAG (110)
assert struct.unpack_from('<I', d, 0x147d318)[0] == 0x394056e2
struct.pack_into('<I', d, 0x147d318, enc_b(0x147d318, sh['inc_wa_stub']))
print('patch move_handlers waza array')
# Static Held Items: en FieldManager.EventWildBattle(mons, lv, ...) asignar objeto
# equipado al Pokemon salvaje de evento antes de devolver el miembro del equipo.
assert struct.unpack_from('<I', d, 0x11acb3c)[0] == enc_bl(0x11acb3c, 0x1819b14)
struct.pack_into('<I', d, 0x11acb3c, enc_bl(0x11acb3c, sh['mnu_inc_eventwild_item']))
print('patch static_held_items 0x11acb3c')
# Swarm Forms: ruta de asset via catalogo (soporta forma empaquetada) y nombre sin bits de forma.
assert struct.unpack_from('<I', d, 0x186163c)[0] == enc_bl(0x186163c, 0x1d6f89c)
struct.pack_into('<I', d, 0x186163c, enc_bl(0x186163c, sh['mnu_inc_swarm_load']))
assert struct.unpack_from('<I', d, 0x1718654)[0] == enc_b(0x1718654, 0x18d8550)
struct.pack_into('<I', d, 0x1718654, enc_b(0x1718654, sh['mnu_inc_mons_word']))
print('patch swarm_forms load+name')
bss_start=0x344da10; _,secs_h=elf_sections(HELF); bss_sec=[x for x in secs_h if x['name']=='.bss'][0]; assert bss_sec['addr']==bss_start; bss_size=bss_sec['size']
phoff=struct.unpack_from('<Q',d,0x20)[0]; phentsize=struct.unpack_from('<H',d,0x36)[0]; phnum=struct.unpack_from('<H',d,0x38)[0]
for i in range(phnum):
    o=phoff+i*phentsize; p_type,p_flags=struct.unpack_from('<II',d,o); p_offset,p_vaddr,p_paddr,p_filesz,p_memsz,p_align=struct.unpack_from('<QQQQQQ',d,o+8)
    if p_type==1 and (p_flags&2):
        end=p_vaddr+p_memsz; assert bss_start>=end-0x10
        newmemsz=p_memsz+((bss_start+bss_size)-end)+0x1000
        struct.pack_into('<Q',d,o+40,newmemsz); print('RW memsz',hex(p_memsz),'->',hex(newmemsz))
shoff=struct.unpack_from('<Q',d,0x28)[0]; shentsize=struct.unpack_from('<H',d,0x3a)[0]; shnum=struct.unpack_from('<H',d,0x3c)[0]; shstrndx=struct.unpack_from('<H',d,0x3e)[0]
shstr_off=struct.unpack_from('<Q',d,shoff+shstrndx*shentsize+0x18)[0]
for i in range(shnum):
    o=shoff+i*shentsize; nameoff=struct.unpack_from('<I',d,o)[0]; addr,off,size=struct.unpack_from('<QQQ',d,o+0x10)
    e=d.find(b'\0',shstr_off+nameoff); nm=d[shstr_off+nameoff:e].decode('latin1')
    if nm=='.bss':
        assert addr+size==bss_start; struct.pack_into('<Q',d,o+0x20,size+bss_size); print('.bss size',hex(size),'->',hex(size+bss_size))
open(DST,'wb').write(d); print('written',DST,len(d))
