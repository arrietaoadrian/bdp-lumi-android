ENTRY(hook_sendvalue)
SECTIONS {
  .text5 0xef455c : {
    *(.text.inc5*)
    tramp_prepara = .; . = . + 16;
    tramp_setuptrainer = .; . = . + 16;
    tramp_ugcreate = .; . = . + 16;
    tramp_ugpokedata = .; . = . + 16;
    tramp_resetscript = .; . = . + 16;
    tramp_escape = .; . = . + 16;
    tramp_bonk = .; . = . + 16;
    tramp_surfend = .; . = . + 16;
    tramp_runaway = .; . = . + 16;
    tramp_pa_execute = .; . = . + 16;
    tramp_swarmzone = .; . = . + 16;
    tramp_onevententer = .; . = . + 16;
    tramp_fe_awake = .; . = . + 16;
  }
  .text4 0x100c22c : {
    *(.text.inc*)
    tramp_psw_setup = .; . = . + 16;
    tramp_wm_setup = .; . = . + 16;
    tramp_box_setup = .; . = . + 16;
  }
  .text2 0x12c28bc : { *(.cave2) }
  .cave6 0xf39408 : { *(.cave6) }
  .cave7 0xf5ed34 : { *(.cave7) }
  .cave8 0xfdd20c : { *(.cave8) }
  .cave9 0x101baa0 : { *(.cave9) }
  .cave10 0x10514c8 : { *(.cave10) }
  .cave11 0x1088bd4 : { *(.cave11) }
  .rodata 0x14ae250 : { *(.rodata*) }
  .text3 0x1561d14 : {
    mnu_cave_start = .;
    *(.cave3)
    *(.text.evc*)
    *(.text.itm*)
    *(.text.mnu*)
  }
  .text 0x2339a34 : {
    *(.text.hook_tick)
    *(.text.tick)
    *(.text.hook_sample)
    *(.text.hook_init)
    *(.text.hook_sendvalue)
    *(.text.get_env)
    *(.text.cancel_vib)
    *(.text.set_vib)
    *(.text.set_light)
    *(.text.make_req)
    *(.text*)
    tramp_sv = .; . = . + 16;
    tramp_sample = .; . = . + 16;
    tramp_init = .; . = . + 16;
    tramp_apply = .; . = . + 16;
    tramp_ui = .; . = . + 16;
    tramp_cmd = .; . = . + 16;
    tramp_subitem = .; . = . + 16;
    tramp_ctxsel = .; . = . + 16;
    tramp_namedone = .; . = . + 16;
    tramp_b11 = .; . = . + 16;
    tramp_setenc = .; . = . + 16;
    tramp_checkfield = .; . = . + 16;
    tramp_usefield = .; . = . + 16;
    tramp_canspray = .; . = . + 16;
    tramp_isusespray = .; . = . + 16;
    tramp_initspec = .; . = . + 16;
    tramp_collect = .; . = . + 16;
    tramp_lastproc = .; . = . + 16;
    tramp_getform = .; . = . + 16;
    tramp_psa_setup = .; . = . + 16;
    tramp_bagreload = .; . = . + 16;
  }
  .bss 0x344da10 (NOLOAD) : { *(.bss*) *(COMMON) }
  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }
}
