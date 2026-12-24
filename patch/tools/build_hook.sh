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
  -o hook_final.elf hook_final.o hook_evcmd.o hook_items.o hook_menu.o hook_incense.o

python3 "$PATCH/patch_final.py"
echo "Listo: libil2cpp_final.so y hook_final.elf"
