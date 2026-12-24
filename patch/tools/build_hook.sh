#!/system/bin/sh
# Compila el hook nativo (DS4 + comandos ev_script Luminescent) y genera libil2cpp_final.so.
# Uso: bash patch/tools/build_hook.sh   (desde la raiz del repo; necesita libil2cpp.so original en el cwd)
set -e
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
PATCH="$ROOT/patch"
CC=aarch64-linux-android-clang
LD=ld.lld

$CC -Oz -fPIC -ffreestanding -fno-stack-protector -fno-asynchronous-unwind-tables \
  -I/data/data/com.termux/files/usr/include -c "$PATCH/hook_final.c" -o hook_final.o
$CC -Oz -fPIC -ffreestanding -fno-stack-protector -fno-asynchronous-unwind-tables \
  -ffunction-sections -I/data/data/com.termux/files/usr/include -c "$PATCH/hook_evcmd.c" -o hook_evcmd.o

$CC -Oz -fPIC -ffreestanding -fno-stack-protector -fno-asynchronous-unwind-tables \
  -ffunction-sections -I/data/data/com.termux/files/usr/include -c "$PATCH/hook_items.c" -o hook_items.o
$CC -Oz -fPIC -ffreestanding -fno-stack-protector -fno-asynchronous-unwind-tables \
  -ffunction-sections -I/data/data/com.termux/files/usr/include -c "$PATCH/hook_menu.c" -o hook_menu.o
$CC -Oz -fPIC -ffreestanding -fno-stack-protector -fno-asynchronous-unwind-tables \
  -ffunction-sections -I/data/data/com.termux/files/usr/include -c "$PATCH/hook_incense.c" -o hook_incense.o
$CC -Oz -fPIC -ffreestanding -fno-stack-protector -fno-asynchronous-unwind-tables \
  -ffunction-sections -I/data/data/com.termux/files/usr/include -c "$PATCH/hook_battle.c" -o hook_battle.o

$LD -T "$PATCH/hook_final.ld" \
  --defsym=clock_gettime=0xbdb9a0 --defsym=dlopen=0xbdba70 \
  --defsym=dlsym=0xbdd230 --defsym=__android_log_print=0xbdcbb0 \
  --defsym=evc_get_pokemon_param=0xebf320 --defsym=evc_get_pokemon_formno=0xebf3ec \
  --defsym=evc_playerwork_getint=0x1569ef8 --defsym=evc_playerwork_setint=0x1574a20 \
  --defsym=evc_playerwork_getparty=0x1569c60 --defsym=evc_partymember_remove=0x181bb90 \
  --defsym=evc_box_clearpokemon=0x14c0ae0 --defsym=evc_coreparam_isnull=0x1814d6c \
  --defsym=evc_coreparam_isegg=0x1811bdc --defsym=evc_coreparam_changeform=0x1812ac4 \
  --defsym=evc_zukan_setpoke=0x10150e4 --defsym=evc_gameobject_find=0x1e853a0 \
  --defsym=evc_gameobject_getcomponent=0x1e7cae4 --defsym=evc_collider_setenabled=0x233edcc \
  --defsym=evc_evdata_getstring=0x1149e48 --defsym=il2cpp_domain_get=0xceaa34 \
  --defsym=il2cpp_domain_get_assemblies=0xceaa40 --defsym=il2cpp_assembly_get_image=0xcea414 \
  --defsym=il2cpp_class_from_name=0xcea440 --defsym=il2cpp_class_get_type=0xcea4a8 \
  --defsym=il2cpp_type_get_object=0xceae48 --defsym=item_iswazamachine=0x12b75e4 \
  --defsym=q_list_add_param=0x22b3bd8 --defsym=q_param_ctor=0x16983f4 \
  --defsym=evc_collect_remind=0x18103dc --defsym=evc_evdm_inst=0xe9ceb8 \
  --defsym=evc_add_waza_empty=0x180fe74 --defsym=evc_learn_waza=0xee2f3c \
  --defsym=evc_name_in_poke=0xec149c --defsym=evc_partymember_getindex=0x181c2c0 \
  --defsym=action_ctor=0x1e0e914 --defsym=uim_get_instance=0x1a66800 \
  --defsym=uim_create_waza=0x14a4054 --defsym=uiwaza_open=0x150fe18 \
  --defsym=il2cpp_object_new=0xcead40 --defsym=il2cpp_class_get_method_from_name=0xcea468 \
  --defsym=evc_prefs_get=0x1a68850 --defsym=q_metadata_init=0xd61a50 \
  --defsym=evc_tmp_set_text=0x15e7fac \
  --defsym=iteminfo_get_id=0x142f930 --defsym=pw_getbool=0x156a28c \
  --defsym=pw_getzone=0x156d290 --defsym=gm_getfieldenc=0x11de158 \
  --defsym=uibag_openctx=0x12254cc --defsym=msgwin_open=0x12828fc \
  --defsym=msgwin_close=0x1282a84 --defsym=bag_reload=0x129ecd8 \
  --defsym=bag_setactive=0x129e524 --defsym=str_alloc=0x1d6a6c4 \
  --defsym=pw_setbool=0x1574aac --defsym=evc_jumplabel=0xea1624 \
  --defsym=pmluse_get_instance=0x1c1118c --defsym=pw_getitem=0x157562c \
  --defsym=core_checkwaza=0x180f7c0 --defsym=core_havewaza=0x180efb0 \
  --defsym=hashset_add=0x1f9eec8 --defsym=cbuf_ctor=0x1f21e88 \
  --defsym=core_is_training=0x180db50 --defsym=core_get_talent=0x180db10 \
  --defsym=core_get_power=0x180cc48 --defsym=core_get_effort=0x180df6c \
  --defsym=core_get_hp=0x180cf04 --defsym=core_get_maxhp=0x180cca0 \
  --defsym=comp_get_gameobject=0x1e7ca20 --defsym=go_get_active=0x1e84f68 \
  --defsym=go_setactive=0x1e84f18 --defsym=transform_childcount=0x1f2e6ac \
  --defsym=transform_getchild=0x1f2eb3c --defsym=input_is_push=0x108d44c \
  --defsym=ui_text_setup=0x150dce4 --defsym=digit_word=0x1718e40 \
  --defsym=core_get_mezapa=0x1813e20 --defsym=waza_gettype=0x1819af4 \
  --defsym=itemwork_additem=0x12b6658 --defsym=random_range=0x1eb2ff0 \
  --defsym=comp_get_transform=0x1e7c9e0 --defsym=transform_setsibling=0x1f2e7ac \
  --defsym=core_change_formno=0x1812ac4 --defsym=ug_target=0x10f6230 \
  --defsym=flag_set=0x11d7b1c --defsym=section_getrule=0x186d41c \
  --defsym=section_getcompetitor=0x186d454 --defsym=pw_getparty=0x1569c60 \
  --defsym=core_get_item=0x1811f04 --defsym=core_get_monsno=0x180d5a4 \
  --defsym=core_get_formno=0x180d5c0 --defsym=personal_getdata=0x1c11ab4 \
  --defsym=core_setitem=0x1811f28 --defsym=core_isegg=0x1811bdc \
  --defsym=core_gettokusei=0x18110b0 --defsym=party_getmember=0x1819b14 \
  --defsym=mainmodule_getbvs=0x17aa478 --defsym=bvs_getturncount=0x103f3f0 \
  --defsym=leaven_coro=0x17ab8e8 --defsym=setcommonparam=0x1376954 \
  --defsym=btl_getvalue=0x1758034 --defsym=common_geteventvar=0x1469218 \
  --defsym=common_rewriteeventvar=0x14692d8 --defsym=common_muleventvar=0x1469330 \
  --defsym=waza_getflag=0x15d4f48 --defsym=codegen_new=0xd61b18 \
  --defsym=codegen_array_new=0xd61a60 --defsym=handlergetfunc_ctor=0xf98054 \
  --defsym=eventhandler_ctor=0x14723f8 --defsym=eventhandlertable_ctor=0x147272c \
  --defsym=waza_handlergetfunc_ctor=0x17a98f4 --defsym=common_getpokeparam=0x14694f8 \
  --defsym=btl_getfriendship=0x17558f8 --defsym=calc_randrange=0x15d6808 \
  --defsym=common_getworkvalue=0x14693f4 --defsym=common_setworkvalue=0x1469460 \
  --defsym=common_getsubid=0x14693a8 --defsym=common_checkshowdown=0x146ebf4 \
  --defsym=common_getground=0x14697c4 --defsym=common_getfrontpokeid=0x14698e8 \
  --defsym=common_decidewazatargetauto=0x146cd84 --defsym=common_getpartydata=0x146eccc \
  --defsym=common_searchbypokeid=0x14699d4 --defsym=common_isfriendpokeid=0x1469774 \
  --defsym=common_pokeidtos=0x1469658 --defsym=common_checkpokesick=0x146e7b4 \
  --defsym=common_checkitemusable=0x146ef88 --defsym=common_checkunbreakable=0x146d46c \
  --defsym=common_checkcantsteal=0x146d710 --defsym=common_doroboucheck=0x146e3dc \
  --defsym=common_getcompetitor=0x1469a2c --defsym=common_swapitem=0x146b8b0 \
  --defsym=common_setitem=0x146b814 --defsym=common_setwazaeffectindex=0x146c7a8 \
  --defsym=common_addfieldeffect=0x146b17c --defsym=common_addsick=0x146a428 \
  --defsym=common_curesick=0x146a2e8 --defsym=common_changetype=0x146aa08 \
  --defsym=common_consumeitem=0x146bb14 --defsym=common_rankeffect=0x146a5c4 \
  --defsym=common_damage=0x146a078 --defsym=common_shrink=0x146bf50 \
  --defsym=common_freefallstart=0x146c9f4 --defsym=common_freefallrelease=0x146ca90 \
  --defsym=common_rewritefailcause=0x1469300 \
  --defsym=btl_getid=0x17546e4 --defsym=btl_getitem=0x175a394 \
  --defsym=btl_getmonsno=0x1757ac8 --defsym=btl_checksick=0x1754770 \
  --defsym=btl_checknemuri=0x1754720 --defsym=btl_ismatchtype=0x175a1d0 \
  --defsym=btl_wazasearchidx=0x1759fc0 --defsym=btl_wazagetpp=0x1759758 \
  --defsym=btl_wazagetid=0x17591b4 --defsym=btl_turnflagget=0x175a490 \
  --defsym=btl_hensincheck=0x175cfe0 --defsym=btl_getpoketype=0x175a12c \
  --defsym=btlparty_getmemberconst=0x17554bc \
  --defsym=waza_isdamage=0x15d4f98 --defsym=waza_getsickper=0x15d4ecc \
  --defsym=wazadata_gettype=0x15d4ed4 \
  --defsym=calc_getrand=0x15d6788 --defsym=calc_quotmaxhp=0x15d6d88 \
  --defsym=calc_quotmaxhpzero=0x15d6d24 --defsym=calc_isoccurper=0x15d7b00 \
  --defsym=calc_makedefaultsickcont=0x15d6ab4 --defsym=calc_itemismail=0x15d7218 \
  --defsym=sickcont_maketurn=0x186b6c8 --defsym=sickcont_maketurnparam=0x186b738 \
  --defsym=itemwork_getitemdata=0x12b6aec --defsym=itemwork_isadditem=0x12b67c0 \
  --defsym=strparam_setup=0x15d46d8 --defsym=strparam_addarg=0x15d4748 \
  --defsym=waza_common_korogaru_unlock=0xfa256c --defsym=waza_removehandlerforce=0xf987f4 \
  --defsym=waza_sideeffectstdmsg=0xfae43c --defsym=field_isgroundeffective=0x105e4bc \
  --defsym=section_checkencore=0x186da60 --defsym=section_getpokepos=0x186d36c \
  --defsym=interrupt_processaction=0x1971098 --defsym=eventlauncher_getwazaparam=0x1473480 \
  --defsym=mainmodule_isfriendpokeid=0x17b1d44 --defsym=pokeaction_getwazaid=0x17baa00 \
  --defsym=tables_issakidori=0x15d9df4 --defsym=poketype_makepure=0x1866cac \
  --defsym=poketype_split=0x1866cd8 --defsym=setconstvalue=0x10536dc \
  --defsym=wa_ret=0x147d328 --defsym=common_formchange=0x146c70c \
  --defsym=common_guardwazasick=0x146e290 --defsym=btl_getformno=0x17558f0 \
  --defsym=data_get_catalog=0x11d5158 --defsym=string_concat=0x1d6fe64 \
  --defsym=string_format=0x1d6f89c --defsym=get_name_model=0x18d8550 \
  --defsym=em_get_active_player=0x1102bb4 --defsym=stop_cross_input=0x10d20d4 \
  --defsym=evdm_jumplabel=0xea1624 \
  -o hook_final.elf hook_final.o hook_evcmd.o hook_items.o hook_menu.o hook_incense.o hook_battle.o

python3 "$PATCH/patch_final.py"
echo "Listo: libil2cpp_final.so y hook_final.elf"
