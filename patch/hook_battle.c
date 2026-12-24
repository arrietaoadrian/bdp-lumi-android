// Battle handlers (Luminescent): Move Handlers completos.
// Usa Handler.Waza (tabla ampliada de 310 a 349 entradas) y helpers de secciones.

typedef int i32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef signed char i8;

extern int __android_log_print(int prio, const char *tag, const char *fmt, ...);
extern char mnu_cave_start[];
extern char tramp_pa_execute[] __asm__("tramp_pa_execute");

extern void *codegen_new(void *klass);
extern void *codegen_array_new(void *klass, i32 size);
extern void *il2cpp_class_get_method_from_name(void *klass, const char *name, int argc);
extern void handlergetfunc_ctor(void *self, void *target, void *method);
extern void waza_handlergetfunc_ctor(void *self, void *target, void *method);
extern void eventhandler_ctor(void *self, void *target, void *method);
extern void eventhandlertable_ctor(void *self, i32 eventId, void *handler);

extern i32 common_geteventvar(void **args, i32 label, void *mi);
extern i32 common_formchange(void **args, void **desc, void *mi);
extern i32 common_guardwazasick(void **args, i32 pokeID, i32 sick, void *mi);
extern i32 btl_getformno(void *bpp, void *mi);
extern i32 common_rewriteeventvar(void **args, i32 label, i32 val, void *mi);
extern void common_muleventvar(void **args, i32 label, i32 val, void *mi);
extern i32 common_rewritefailcause(void **args, i32 val, void *mi);
extern void *common_getpokeparam(void **args, i32 pokeID, void *mi);
extern i32 common_getworkvalue(void **args, i32 idx, void *mi);
extern void common_setworkvalue(void **args, i32 idx, i32 val, void *mi);
extern i32 common_getsubid(void **args, void *mi);
extern i32 common_checkshowdown(void **args, void *mi);
extern i32 common_getground(void **args, void *mi);
extern i32 common_getfrontpokeid(void **args, u8 *pos, void *mi);
extern i32 common_decidewazatargetauto(void **args, i32 pokeID, i32 waza, void *mi);
extern void *common_getpartydata(void **args, i32 pokeID, void *mi);
extern void *common_searchbypokeid(void **args, i32 pokeID, i32 skipG, i32 skipN, void *mi);
extern i32 common_isfriendpokeid(void **args, i32 a, i32 b, void *mi);
extern i32 common_pokeidtos(void **args, u8 *pokeID, void *mi);
extern i32 common_checkpokesick(void **args, i32 pokeID, void *mi);
extern i32 common_checkitemusable(void **args, i32 pokeID, void *mi);
extern i32 common_checkunbreakable(i32 monsno, i32 item, void *mi);
extern i32 common_checkcantsteal(void **args, i32 atk, i32 target, void *mi);
extern i32 common_doroboucheck(void **args, i32 pokeID, void *mi);
extern i32 common_getcompetitor(void **args, void *mi);
extern i32 common_swapitem(void **args, void **desc, void *mi);
extern i32 common_setitem(void **args, void **desc, void *mi);
extern void common_setwazaeffectindex(void **args, void **desc, void *mi);
extern i32 common_addfieldeffect(void **args, void **desc, void *mi);
extern i32 common_addsick(void **args, void **desc, void *mi);
extern i32 common_curesick(void **args, void **desc, void *mi);
extern i32 common_changetype(void **args, void **desc, void *mi);
extern void common_consumeitem(void **args, void **desc, void *mi);
extern i32 common_rankeffect(void **args, void **desc, void *mi);
extern i32 common_damage(void **args, void **desc, void *mi);
extern i32 common_shrink(void **args, void **desc, void *mi);
extern i32 common_freefallstart(void **args, void **desc, void *mi);
extern void common_freefallrelease(void **args, void **desc, void *mi);

extern i32 btl_getvalue(void *bpp, i32 id, void *mi);
extern i32 btl_getfriendship(void *bpp, void *mi);
extern i32 btl_getid(void *bpp, void *mi);
extern i32 btl_getitem(void *bpp, void *mi);
extern i32 btl_getmonsno(void *bpp, void *mi);
extern i32 btl_checksick(void *bpp, i32 sick, void *mi);
extern i32 btl_checknemuri(void *bpp, i32 mode, void *mi);
extern i32 btl_ismatchtype(void *bpp, i32 type, void *mi);
extern i32 btl_wazasearchidx(void *bpp, i32 waza, void *mi);
extern i32 btl_wazagetpp(void *bpp, i32 idx, void *mi);
extern i32 btl_wazagetid(void *bpp, i32 idx, void *mi);
extern i32 btl_turnflagget(void *bpp, i32 flag, void *mi);
extern i32 btl_hensincheck(void *bpp, void *mi);
extern i32 btl_getpoketype(void *bpp, void *mi);
extern void *btlparty_getmemberconst(void *party, i32 idx, void *mi);

extern i32 waza_getflag(i32 id, i32 flag, void *mi);
extern i32 waza_isdamage(i32 id, void *mi);
extern i32 waza_getsickper(i32 id, void *mi);
extern i32 wazadata_gettype(i32 id, void *mi);

extern i32 calc_getrand(i32 range, void *mi);
extern i32 calc_randrange(i32 a, i32 b, void *mi);
extern i32 calc_quotmaxhp(void *bpp, i32 denom, i32 useBeforeG, void *mi);
extern i32 calc_quotmaxhpzero(void *bpp, i32 denom, i32 useBeforeG, void *mi);
extern i32 calc_isoccurper(i32 per, void *mi);
extern u64 calc_makedefaultsickcont(i32 sick, i32 cause, i32 cant, void *mi);
extern i32 calc_itemismail(i32 item, void *mi);

extern u64 sickcont_maketurn(i32 cause, i32 turns, void *mi);
extern u64 sickcont_maketurnparam(i32 cause, i32 turns, i32 param, void *mi);

extern void *itemwork_getitemdata(i32 item, void *mi);
extern i32 itemwork_isadditem(i32 item, i32 num, void *mi);
extern i32 itemwork_additem(i32 item, i32 num, void *mi);

extern void strparam_setup(void *sp, i32 type, i32 id, void *mi);
extern void strparam_addarg(void *sp, i32 arg, void *mi);
extern void waza_common_korogaru_unlock(void **args, u8 pokeID, void *mi);
extern void waza_removehandlerforce(void *es, u8 pokeID, i32 subid, void *mi);
extern i32 waza_sideeffectstdmsg(void **args, u8 *pokeID, i32 side, i32 effect, u64 *cont, i32 strID, void *mi);
extern i32 field_isgroundeffective(void **args, u8 pokeID, void *mi);
extern i32 section_checkencore(void *section, void *action, void *mi);
extern i32 section_getpokepos(void *section, u8 pokeID, void *mi);
extern void interrupt_processaction(void *section, void *action, void *mi);
extern void eventlauncher_getwazaparam(void *el, i32 waza, i32 org, i32 gsrc, i32 pri, void *bpp, void *wp, void *mi);
extern i32 mainmodule_isfriendpokeid(void *mm, i32 a, i32 b, void *mi);
extern i32 pokeaction_getwazaid(void *action, void *mi);
extern i32 tables_issakidori(i32 waza, void *mi);
extern i32 poketype_makepure(i32 type);
extern void poketype_split(i32 pair, u8 *a, u8 *b, u8 *c);

// Event IDs
#define EV_WAZA_POWER 70
#define EV_WAZA_POWER_BASE 69
#define EV_WAZA_DMG_PROC1 88
#define EV_WAZA_DMG_PROC3 90
#define EV_WAZA_EXECUTE_NO_EFFECT 40
#define EV_CHECK_POKE_HIDE 189
#define EV_FIELD_EFFECT_CALL 194
#define EV_UNCATEGORIZE_WAZA_NO_TARGET 197
#define EV_UNCATEGORIZE_WAZA 196
#define EV_NOEFFECT_CHECK_L2 54
#define EV_REQWAZA_PARAM 26
#define EV_WAZA_EXECUTE_CHECK_3RD 34
#define EV_WAZA_CALL_DECIDE 36
#define EV_DECIDE_TARGET 45
#define EV_WAZA_DMG_REACTION 95
#define EV_TURNCHECK_END 146
#define EV_CHECK_DELAY_WAZA 6
#define EV_WAZA_EXECUTE_EFFECTIVE 39
#define EV_MEMBER_OUT_FIXED 104
#define EV_DAMAGEPROC_END_HIT_REAL 162
#define EV_WAZA_EXE_START 38
#define EV_CALC_HIT_CANCEL 62
#define EV_WAZA_PARAM 42
#define EV_WAZA_EXECUTE_DONE 41
#define EV_CHECK_TAMETURN_FAIL 182
#define EV_CHECK_WAZA_ROB 28
#define EV_ADDSICK_CHECKFAIL 126
#define EV_ADDSICK_FAILED 128
#define EV_CHECK_INEMURI 14
#define EV_MEMBER_IN_EVO 208
#define EV_TURNCHECK_DONE 147
#define EV_MEMBER_IN_COMP 111
#define EV_CHANGE_TOKUSEI_AFTER 172
#define EV_TOKUSEI_DISABLE 131
#define EV_ACTPROC_END 2

// EventVar labels
#define L_POKEID 2
#define L_POKEID_ATK 3
#define L_POKEID_DEF 4
#define L_TARGET_POKECNT 5
#define L_POKEID_TARGET1 6
#define L_POKEPOS 13
#define L_POKEPOS_ORG 14
#define L_WAZAID 18
#define L_WAZA_TYPE 22
#define L_SICKID 30
#define L_FAIL_CAUSE 37
#define L_WAZA_POWER 51
#define L_WAZA_POWER_RATIO 52
#define L_DAMAGE 53
#define L_FIX_DAMAGE 58
#define L_FIX_DAMAGE_FLAG 59
#define L_NOEFFECT_FLAG 71
#define L_FAIL_FLAG 72
#define L_MIGAWARI_FLAG 77
#define L_GEN_FLAG 89
#define L_OIUTI_FLAG 110
#define L_SUCCESS_FLAG 120

#define M_RETURN 216
#define M_FRUSTRATION 218
#define M_SONICBOOM 49
#define M_DRAGONRAGE 82
#define M_PSYWAVE 149
#define M_MAGNITUDE 222
#define M_SPIDERWEB 169
#define M_SILVERWIND 318
#define M_OMINOUSWIND 466
#define M_JUMPKICK 26
#define M_SKYUPPERCUT 327
#define M_MUDSPORT 300
#define M_WATERSPORT 346
#define M_LUCKYCHANT 381
#define M_ROTOTILLER 563
#define M_SYNCHRONOISE 485
#define M_PUNISHMENT 386
#define M_TRUMPCARD 376
#define M_REFRESH 287
#define M_MIRRORMOVE 119
#define M_CAPTIVATE 445
#define M_CHIPAWAY 498
#define M_ICEBALL 301
#define M_WRINGOUT 378
#define M_NIGHTMARE 171
#define M_FLAMEBURST 481
#define M_RAGE 99
#define M_ASSIST 274
#define M_BESTOW 516
#define M_BIDE 117
#define M_CAMOUFLAGE 293
#define M_MEFIRST 382
#define M_NATURALGIFT 363
#define M_PURSUIT 228
#define M_SECRETPOWER 290
#define M_SKYDROP 507
#define M_SMELLINGSALTS 265
#define M_SNATCH 289
#define M_THIEF 168
#define M_WAKEUPSLAP 358

#define C6 __attribute__((section(".cave6")))
#define C7 __attribute__((section(".cave7")))
#define C8 __attribute__((section(".cave8")))
#define C9 __attribute__((section(".cave9")))
#define C10 __attribute__((section(".cave10")))
#define C11 __attribute__((section(".cave11")))

static void *inc_cell(u64 vaddr) {
    u64 base;
    __asm__ volatile(
        "adrp %0, mnu_cave_start\n"
        "add %0, %0, #:lo12:mnu_cave_start\n"
        : "=r"(base));
    base -= 0x1561d14UL;
    void **cell = *(void ***)(base + vaddr);
    return cell ? *cell : 0;
}

C6 static void *inc_new_desc(u64 cell, u64 ctor) {
    void *k = inc_cell(cell);
    if (!k) return 0;
    void *o = codegen_new(k);
    if (!o) return 0;
    ((void (*)(void *, void *))ctor)(o, 0);
    return o;
}

C6 static void inc_str_setup(void *sp, i32 type, i32 id) { if (sp) strparam_setup(sp, type, id, 0); }
C6 static void inc_str_addarg(void *sp, i32 arg) { if (sp) strparam_addarg(sp, arg, 0); }

C6 static i32 h_add_field_effect(void **args, u8 pokeID, i32 effect, i32 turns, i32 strType, i32 strID) {
    void *d = inc_new_desc(0x2f481e8, 0x193d1e4);
    if (!d) return 0;
    *(u8 *)((char *)d + 0x10) = pokeID;
    *(i32 *)((char *)d + 0x14) = effect;
    *(u64 *)((char *)d + 0x20) = sickcont_maketurn(pokeID, turns, 0);
    void *msg = *(void **)((char *)d + 0x30);
    inc_str_setup(msg, strType, strID);
    inc_str_addarg(msg, pokeID);
    return common_addfieldeffect(args, &d, 0);
}

C6 static i32 h_add_sick(void **args, u8 cause, u8 target, i32 sickID, u64 sickCont) {
    void *d = inc_new_desc(0x2f46a68, 0x1871200);
    if (!d) return 0;
    *(u8 *)((char *)d + 0x10) = cause;
    *(u8 *)((char *)d + 0x11) = target;
    *(i32 *)((char *)d + 0x14) = sickID;
    *(u64 *)((char *)d + 0x18) = sickCont;
    *(u8 *)((char *)d + 0x20) = 0;
    *(u8 *)((char *)d + 0x22) = 0;
    *(u8 *)((char *)d + 0x23) = 0;
    return common_addsick(args, &d, 0);
}

C6 static i32 h_change_type(void **args, u8 pokeID, i32 typePair, i32 exCause, i32 stdDisable, i32 failEnable, i32 displayTok) {
    void *d = inc_new_desc(0x2fa7448, 0x172d5b0);
    if (!d) return 0;
    *(u8 *)((char *)d + 0x10) = pokeID;
    *(u16 *)((char *)d + 0x12) = (u16)typePair;
    *(i32 *)((char *)d + 0x14) = exCause;
    *(u8 *)((char *)d + 0x18) = (u8)stdDisable;
    *(u8 *)((char *)d + 0x19) = (u8)failEnable;
    *(u8 *)((char *)d + 0x1a) = (u8)displayTok;
    return common_changetype(args, &d, 0);
}

C6 static void h_consume_item(void **args, u8 pokeID, i32 useDisable, i32 kinomiDisable) {
    void *d = inc_new_desc(0x2f9e7a8, 0x172ebd8);
    if (!d) return;
    *(u8 *)((char *)d + 0x10) = pokeID;
    *(u8 *)((char *)d + 0x11) = (u8)useDisable;
    *(u8 *)((char *)d + 0x12) = (u8)kinomiDisable;
    *(u8 *)((char *)d + 0x13) = 0;
    common_consumeitem(args, &d, 0);
}

C6 static i32 h_cure_sick(void **args, u8 cause, i32 sickID, u8 target) {
    void *d = inc_new_desc(0x2fc2dc8, 0x1939d74);
    if (!d) return 0;
    *(u8 *)((char *)d + 0x10) = cause;
    *(i32 *)((char *)d + 0x14) = sickID;
    void *arr = *(void **)((char *)d + 0x18);
    if (arr) *(u8 *)((char *)arr + 0x20) = target;
    *(u8 *)((char *)d + 0x20) = 1;
    *(u8 *)((char *)d + 0x24) = 0;
    *(u8 *)((char *)d + 0x25) = 0;
    return common_curesick(args, &d, 0);
}

C6 static i32 h_damage(void **args, u8 cause, u8 target, i32 damage, i32 disableDead, i32 displayAbility, i32 strType, i32 strID) {
    void *d = inc_new_desc(0x2fbb520, 0x172f0f8);
    if (!d) return 0;
    *(u8 *)((char *)d + 0x10) = cause;
    *(u8 *)((char *)d + 0x11) = target;
    *(u16 *)((char *)d + 0x12) = (u16)damage;
    *(u8 *)((char *)d + 0x14) = 0;
    *(u8 *)((char *)d + 0x15) = cause;
    *(u8 *)((char *)d + 0x17) = (u8)disableDead;
    *(u8 *)((char *)d + 0x18) = (u8)displayAbility;
    void *msg = *(void **)((char *)d + 0x20);
    inc_str_setup(msg, strType, strID);
    inc_str_addarg(msg, target);
    return common_damage(args, &d, 0);
}

C6 static i32 h_rank_effect(void **args, u8 cause, u8 target, i32 rankType, i32 rankVolume, i32 displayAbility, i32 ignoreSub, i32 messageOnFail, i32 byWaza) {
    void *d = inc_new_desc(0x2f8ae58, 0x17329a8);
    if (!d) return 0;
    *(u8 *)((char *)d + 0x10) = cause;
    *(u8 *)((char *)d + 0x11) = 1;
    void *arr = *(void **)((char *)d + 0x18);
    if (arr) *(u8 *)((char *)arr + 0x20) = target;
    *(i32 *)((char *)d + 0x20) = rankType;
    *(i8 *)((char *)d + 0x24) = (i8)rankVolume;
    *(u8 *)((char *)d + 0x25) = 0;
    *(u8 *)((char *)d + 0x2c) = (u8)displayAbility;
    *(u8 *)((char *)d + 0x2e) = (u8)messageOnFail;
    *(u8 *)((char *)d + 0x2f) = (u8)byWaza;
    *(u8 *)((char *)d + 0x32) = (u8)ignoreSub;
    return common_rankeffect(args, &d, 0);
}

C6 static i32 h_shrink(void **args, u8 target, i32 percentage) {
    void *d = inc_new_desc(0x2f896c0, 0x1733f74);
    if (!d) return 0;
    *(u8 *)((char *)d + 0x10) = target;
    *(u8 *)((char *)d + 0x11) = (u8)percentage;
    return common_shrink(args, &d, 0);
}

C6 static void h_set_effect_index(void **args, i32 idx) {
    void *d = inc_new_desc(0x2f9fa08, 0x1733a78);
    if (!d) return;
    *(u8 *)((char *)d + 0x10) = (u8)idx;
    common_setwazaeffectindex(args, &d, 0);
}

// forward declarations
static void h_return(void **args, u8 pokeID);
static void h_frustration(void **args, u8 pokeID);
static void h_sonicboom(void **args, u8 pokeID);
static void h_dragonrage(void **args, u8 pokeID);
static void h_psywave(void **args, u8 pokeID);
static void h_magnitude(void **args, u8 pokeID);
static void h_mudsport(void **args, u8 pokeID);
static void h_watersport(void **args, u8 pokeID);
static void h_luckychant(void **args, u8 pokeID);
static void h_rototiller(void **args, u8 pokeID);
static void h_synchronoise(void **args, u8 pokeID);
static void h_punishment(void **args, u8 pokeID);
static void h_trumpcard(void **args, u8 pokeID);
static void h_refresh(void **args, u8 pokeID);
static void h_mirrormove(void **args, u8 pokeID);
static void h_nightmare(void **args, u8 pokeID);
static void h_flameburst(void **args, u8 pokeID);
static void h_rage_call(void **args, u8 pokeID);
static void h_rage_exec(void **args, u8 pokeID);
static void h_rage_dmg(void **args, u8 pokeID);
static void h_rage_out(void **args, u8 pokeID);
static void h_assist(void **args, u8 pokeID);
static void h_bestow(void **args, u8 pokeID);
static void h_bide_delay(void **args, u8 pokeID);
static void h_bide_check3(void **args, u8 pokeID);
static void h_bide_call(void **args, u8 pokeID);
static void h_bide_target(void **args, u8 pokeID);
static void h_bide_dmgproc(void **args, u8 pokeID);
static void h_bide_dmgreaction(void **args, u8 pokeID);
static void h_bide_turnend(void **args, u8 pokeID);
static void h_camouflage(void **args, u8 pokeID);
static void h_mefirst_req(void **args, u8 pokeID);
static void h_mefirst_power(void **args, u8 pokeID);
static void h_natural_check(void **args, u8 pokeID);
static void h_natural_done(void **args, u8 pokeID);
static void h_natural_param(void **args, u8 pokeID);
static void h_natural_power(void **args, u8 pokeID);
static void h_pursuit_exe(void **args, u8 pokeID);
static void h_pursuit_cancel(void **args, u8 pokeID);
static void h_pursuit_power(void **args, u8 pokeID);
static void h_secretpower(void **args, u8 pokeID);
static void h_skydrop_tame(void **args, u8 pokeID);
static void h_skydrop_noeffect(void **args, u8 pokeID);
static void h_skydrop_exe(void **args, u8 pokeID);
static void h_smelling_power(void **args, u8 pokeID);
static void h_smelling_dmg(void **args, u8 pokeID);
static void h_snatch_rob(void **args, u8 pokeID);
static void h_snatch_turnend(void **args, u8 pokeID);
static void h_snatch_uncat(void **args, u8 pokeID);
static void h_wakeup_power(void **args, u8 pokeID);
static void h_wakeup_dmg(void **args, u8 pokeID);

static void h_ab_stance(void **args, u8 pokeID);
static void h_ab_school_member(void **args, u8 pokeID);
static void h_ab_school_turn(void **args, u8 pokeID);
static void h_ab_shields_member(void **args, u8 pokeID);
static void h_ab_shields_turn(void **args, u8 pokeID);
static void h_ab_shields_sickcheck(void **args, u8 pokeID);
static void h_ab_shields_sickfailed(void **args, u8 pokeID);
static void h_ab_shields_inemuri(void **args, u8 pokeID);
static void h_ab_zen_member(void **args, u8 pokeID);
static void h_ab_zen_changeafter(void **args, u8 pokeID);
static void h_ab_zen_disable(void **args, u8 pokeID);
static void h_ab_zen_actproc(void **args, u8 pokeID);
static void h_ab_zen_turn(void **args, u8 pokeID);
static void *ab_add_stance(void);
static void *ab_add_zen(void);
static void *ab_add_shields(void);
static void *ab_add_school(void);

// ===== MethodInfo pool and Waza table builder =====
static unsigned char g_tpl_add[0x60];
static unsigned char g_tpl_h[0x60];
static unsigned char g_tpl_ability_add[0x60];
static i32 g_tpl_ok;
static unsigned char g_mi_pool[128][0x60];
static i32 g_mi_used;

C6 static void inc_init_templates(void) {
    if (g_tpl_ok) return;
    void *kw = inc_cell(0x2f610c60);
    void *kt = inc_cell(0x2f5e0c8);
    const void *m_add = kw ? il2cpp_class_get_method_from_name(kw, "ADD_KumoNoSu", 0) : 0;
    const void *m_h = kt ? il2cpp_class_get_method_from_name(kt, "handler_TetunoKobusi", 2) : 0;
    const void *m_aa = kt ? il2cpp_class_get_method_from_name(kt, "ADD_HayateNoTsubasa", 1) : 0;
    if (!m_add || !m_h || !m_aa) {
        __android_log_print(4, "BDPHook", "waza tpl missing %p %p", m_add, m_h);
        return;
    }
    for (i32 i = 0; i < 0x60; i++) { g_tpl_add[i] = ((const u8 *)m_add)[i]; g_tpl_h[i] = ((const u8 *)m_h)[i]; g_tpl_ability_add[i] = ((const u8 *)m_aa)[i]; }
    g_tpl_ok = 1;
}

C6 static void *inc_mi_make(const unsigned char *tpl, void *fn) {
    if (g_mi_used >= 128) return 0;
    unsigned char *dst = g_mi_pool[g_mi_used++];
    for (i32 i = 0; i < 0x60; i++) dst[i] = tpl[i];
    *(void **)dst = fn;
    return dst;
}

C6 static void *inc_cb_fn(i32 id) {
    switch (id) {
        case 0: return (void *)&h_return; case 1: return (void *)&h_frustration;
        case 2: return (void *)&h_sonicboom; case 3: return (void *)&h_dragonrage;
        case 4: return (void *)&h_psywave; case 5: return (void *)&h_magnitude;
        case 6: return (void *)&h_mudsport; case 7: return (void *)&h_watersport;
        case 8: return (void *)&h_luckychant; case 9: return (void *)&h_rototiller;
        case 10: return (void *)&h_synchronoise; case 11: return (void *)&h_punishment;
        case 12: return (void *)&h_trumpcard; case 13: return (void *)&h_refresh;
        case 14: return (void *)&h_mirrormove; case 15: return (void *)&h_nightmare;
        case 16: return (void *)&h_flameburst; case 17: return (void *)&h_rage_call;
        case 18: return (void *)&h_rage_exec; case 19: return (void *)&h_rage_dmg;
        case 20: return (void *)&h_rage_out; case 21: return (void *)&h_assist;
        case 22: return (void *)&h_bestow; case 23: return (void *)&h_bide_delay;
        case 24: return (void *)&h_bide_check3; case 25: return (void *)&h_bide_call;
        case 26: return (void *)&h_bide_target; case 27: return (void *)&h_bide_dmgproc;
        case 28: return (void *)&h_bide_dmgreaction; case 29: return (void *)&h_bide_turnend;
        case 30: return (void *)&h_camouflage; case 31: return (void *)&h_mefirst_req;
        case 32: return (void *)&h_mefirst_power; case 33: return (void *)&h_natural_check;
        case 34: return (void *)&h_natural_done; case 35: return (void *)&h_natural_param;
        case 36: return (void *)&h_natural_power; case 37: return (void *)&h_pursuit_exe;
        case 38: return (void *)&h_pursuit_cancel; case 39: return (void *)&h_pursuit_power;
        case 40: return (void *)&h_secretpower; case 41: return (void *)&h_skydrop_tame;
        case 42: return (void *)&h_skydrop_noeffect; case 43: return (void *)&h_skydrop_exe;
        case 44: return (void *)&h_smelling_power; case 45: return (void *)&h_smelling_dmg;
        case 46: return (void *)&h_snatch_rob; case 47: return (void *)&h_snatch_turnend;
        case 48: return (void *)&h_snatch_uncat; case 49: return (void *)&h_wakeup_power;
        case 50: return (void *)&h_wakeup_dmg;
        case 51: return (void *)&h_ab_stance;
        case 52: return (void *)&h_ab_school_member;
        case 53: return (void *)&h_ab_school_turn;
        case 54: return (void *)&h_ab_shields_member;
        case 55: return (void *)&h_ab_shields_turn;
        case 56: return (void *)&h_ab_shields_sickcheck;
        case 57: return (void *)&h_ab_shields_sickfailed;
        case 58: return (void *)&h_ab_shields_inemuri;
        case 59: return (void *)&h_ab_zen_member;
        case 60: return (void *)&h_ab_zen_changeafter;
        case 61: return (void *)&h_ab_zen_disable;
        case 62: return (void *)&h_ab_zen_actproc;
        case 63: return (void *)&h_ab_zen_turn;
        default: return 0;
    }
}

C6 static const char *inc_existing_name(i32 id) {
    switch (id) {
        case 0: return "handler_Tobigeri_NoEffect";
        case 1: return "handler_Tatumaki_checkHide";
        case 2: return "handler_Tagayasu_CheckHide";
        case 3: return "handler_Jisin_damage";
        case 4: return "handler_Jisin_checkHide";
        default: return 0;
    }
}

C6 static const char *inc_alias_add_name(i32 idx) {
    switch (idx) {
        case 6: return "ADD_KumoNoSu";
        case 7: case 8: return "ADD_GensiNoTikara";
        case 20: return "ADD_Meromero";
        case 21: return "ADD_NasiKuzusi";
        case 22: return "ADD_Korogaru";
        case 23: return "ADD_Siboritoru";
        default: return 0;
    }
}

C6 static void *wz_add_0(void);
C6 static void *wz_add_1(void);
C6 static void *wz_add_2(void);
C6 static void *wz_add_3(void);
C6 static void *wz_add_4(void);
C6 static void *wz_add_5(void);
C6 static void *wz_add_6(void);
C6 static void *wz_add_7(void);
C6 static void *wz_add_8(void);
C6 static void *wz_add_9(void);
C6 static void *wz_add_10(void);
C6 static void *wz_add_11(void);
C6 static void *wz_add_12(void);
C6 static void *wz_add_13(void);
C6 static void *wz_add_14(void);
C6 static void *wz_add_15(void);
C6 static void *wz_add_16(void);
C6 static void *wz_add_17(void);
C6 static void *wz_add_18(void);
C6 static void *wz_add_19(void);
C6 static void *wz_add_20(void);
C6 static void *wz_add_21(void);
C6 static void *wz_add_22(void);
C6 static void *wz_add_23(void);
C6 static void *wz_add_24(void);
C6 static void *wz_add_25(void);
C6 static void *wz_add_26(void);
C6 static void *wz_add_27(void);
C6 static void *wz_add_28(void);
C6 static void *wz_add_29(void);
C6 static void *wz_add_30(void);
C6 static void *wz_add_31(void);
C6 static void *wz_add_32(void);
C6 static void *wz_add_33(void);
C6 static void *wz_add_34(void);
C6 static void *wz_add_35(void);
C6 static void *wz_add_36(void);
C6 static void *wz_add_37(void);
C6 static void *wz_add_38(void);
C6 static void *inc_add_fn(i32 idx) {
    switch (idx) {
        case 0: return (void *)&wz_add_0; case 1: return (void *)&wz_add_1;
        case 2: return (void *)&wz_add_2; case 3: return (void *)&wz_add_3;
        case 4: return (void *)&wz_add_4; case 5: return (void *)&wz_add_5;
        case 6: return (void *)&wz_add_6; case 7: return (void *)&wz_add_7;
        case 8: return (void *)&wz_add_8; case 9: return (void *)&wz_add_9;
        case 10: return (void *)&wz_add_10; case 11: return (void *)&wz_add_11;
        case 12: return (void *)&wz_add_12; case 13: return (void *)&wz_add_13;
        case 14: return (void *)&wz_add_14; case 15: return (void *)&wz_add_15;
        case 16: return (void *)&wz_add_16; case 17: return (void *)&wz_add_17;
        case 18: return (void *)&wz_add_18; case 19: return (void *)&wz_add_19;
        case 20: return (void *)&wz_add_20; case 21: return (void *)&wz_add_21;
        case 22: return (void *)&wz_add_22; case 23: return (void *)&wz_add_23;
        case 24: return (void *)&wz_add_24; case 25: return (void *)&wz_add_25;
        case 26: return (void *)&wz_add_26; case 27: return (void *)&wz_add_27;
        case 28: return (void *)&wz_add_28; case 29: return (void *)&wz_add_29;
        case 30: return (void *)&wz_add_30; case 31: return (void *)&wz_add_31;
        case 32: return (void *)&wz_add_32; case 33: return (void *)&wz_add_33;
        case 34: return (void *)&wz_add_34; case 35: return (void *)&wz_add_35;
        case 36: return (void *)&wz_add_36; case 37: return (void *)&wz_add_37;
        case 38: return (void *)&wz_add_38;
        default: return 0;
    }
}

static void *g_wz_tables[39];

C6 static void *inc_make_table_multi(i32 n, const i32 *ids, const i32 *descs) {
    void *arr = codegen_array_new(inc_cell(0x2f31818), n);
    void *evk = inc_cell(0x2f2abb8);
    void *tblk = inc_cell(0x2f86ae8);
    void *kw = inc_cell(0x2f610c60);
    if (!arr || !evk || !tblk || !kw) return 0;
    for (i32 i = 0; i < n; i++) {
        void *mi = 0;
        if (descs[i] >= 0) {
            void *fn = inc_cb_fn(descs[i]);
            if (fn) mi = inc_mi_make(g_tpl_h, fn);
        } else {
            const char *nm = inc_existing_name(-descs[i] - 1);
            if (nm) mi = il2cpp_class_get_method_from_name(kw, nm, 2);
        }
        if (!mi) continue;
        void *ev = codegen_new(evk);
        if (!ev) return 0;
        eventhandler_ctor(ev, 0, mi);
        void *tbl = codegen_new(tblk);
        if (!tbl) return 0;
        eventhandlertable_ctor(tbl, ids[i], ev);
        *(void **)((char *)arr + 0x20 + i * 8) = tbl;
    }
    return arr;
}

#define SET_E(k, ev, d) do { ids[k] = (ev); descs[k] = (d); } while (0)

C6 static void *inc_get_table(i32 idx) {
    if (g_wz_tables[idx]) return g_wz_tables[idx];
    i32 ids[8];
    i32 descs[8];
    i32 n = 0;
    switch (idx) {
        case 0: n = 1; SET_E(0, EV_WAZA_POWER, 0); break;
        case 1: n = 1; SET_E(0, EV_WAZA_POWER, 1); break;
        case 2: n = 1; SET_E(0, EV_WAZA_DMG_PROC1, 2); break;
        case 3: n = 1; SET_E(0, EV_WAZA_DMG_PROC1, 3); break;
        case 4: n = 1; SET_E(0, EV_WAZA_DMG_PROC1, 4); break;
        case 5: n = 3; SET_E(0, EV_WAZA_POWER, 5); SET_E(1, EV_WAZA_DMG_PROC3, -4); SET_E(2, EV_CHECK_POKE_HIDE, -5); break;
        case 9: n = 1; SET_E(0, EV_WAZA_EXECUTE_NO_EFFECT, -1); break;
        case 10: n = 1; SET_E(0, EV_CHECK_POKE_HIDE, -2); break;
        case 11: n = 1; SET_E(0, EV_FIELD_EFFECT_CALL, 6); break;
        case 12: n = 1; SET_E(0, EV_FIELD_EFFECT_CALL, 7); break;
        case 13: n = 1; SET_E(0, EV_UNCATEGORIZE_WAZA_NO_TARGET, 8); break;
        case 14: n = 2; SET_E(0, EV_NOEFFECT_CHECK_L2, 9); SET_E(1, EV_CHECK_POKE_HIDE, -3); break;
        case 15: n = 1; SET_E(0, EV_NOEFFECT_CHECK_L2, 10); break;
        case 16: n = 1; SET_E(0, EV_WAZA_POWER_BASE, 11); break;
        case 17: n = 1; SET_E(0, EV_WAZA_POWER_BASE, 12); break;
        case 18: n = 1; SET_E(0, EV_UNCATEGORIZE_WAZA, 13); break;
        case 19: n = 1; SET_E(0, EV_REQWAZA_PARAM, 14); break;
        case 24: n = 1; SET_E(0, EV_ADDSICK_CHECKFAIL, 15); break;
        case 25: n = 1; SET_E(0, EV_DAMAGEPROC_END_HIT_REAL, 16); break;
        case 26: n = 4; SET_E(0, EV_WAZA_CALL_DECIDE, 17); SET_E(1, EV_WAZA_EXECUTE_EFFECTIVE, 18); SET_E(2, EV_WAZA_DMG_REACTION, 19); SET_E(3, EV_MEMBER_OUT_FIXED, 20); break;
        case 27: n = 1; SET_E(0, EV_REQWAZA_PARAM, 21); break;
        case 28: n = 1; SET_E(0, EV_UNCATEGORIZE_WAZA, 22); break;
        case 29: n = 7; SET_E(0, EV_CHECK_DELAY_WAZA, 23); SET_E(1, EV_WAZA_EXECUTE_CHECK_3RD, 24); SET_E(2, EV_WAZA_CALL_DECIDE, 25); SET_E(3, EV_DECIDE_TARGET, 26); SET_E(4, EV_WAZA_DMG_PROC1, 27); SET_E(5, EV_WAZA_DMG_REACTION, 28); SET_E(6, EV_TURNCHECK_END, 29); break;
        case 30: n = 1; SET_E(0, EV_UNCATEGORIZE_WAZA, 30); break;
        case 31: n = 2; SET_E(0, EV_REQWAZA_PARAM, 31); SET_E(1, EV_WAZA_POWER, 32); break;
        case 32: n = 4; SET_E(0, EV_WAZA_EXECUTE_CHECK_3RD, 33); SET_E(1, EV_WAZA_EXECUTE_DONE, 34); SET_E(2, EV_WAZA_PARAM, 35); SET_E(3, EV_WAZA_POWER_BASE, 36); break;
        case 33: n = 3; SET_E(0, EV_WAZA_EXE_START, 37); SET_E(1, EV_CALC_HIT_CANCEL, 38); SET_E(2, EV_WAZA_POWER, 39); break;
        case 34: n = 1; SET_E(0, EV_DAMAGEPROC_END_HIT_REAL, 40); break;
        case 35: n = 3; SET_E(0, EV_CHECK_TAMETURN_FAIL, 41); SET_E(1, EV_NOEFFECT_CHECK_L2, 42); SET_E(2, EV_WAZA_EXE_START, 43); break;
        case 36: n = 2; SET_E(0, EV_WAZA_POWER, 44); SET_E(1, EV_DAMAGEPROC_END_HIT_REAL, 45); break;
        case 37: n = 3; SET_E(0, EV_CHECK_WAZA_ROB, 46); SET_E(1, EV_TURNCHECK_END, 47); SET_E(2, EV_UNCATEGORIZE_WAZA, 48); break;
        case 38: n = 2; SET_E(0, EV_WAZA_POWER, 49); SET_E(1, EV_DAMAGEPROC_END_HIT_REAL, 50); break;
        case 39: n = 1; SET_E(0, EV_WAZA_CALL_DECIDE, 51); break;
        case 40: n = 5; SET_E(0, EV_MEMBER_IN_COMP, 59); SET_E(1, EV_CHANGE_TOKUSEI_AFTER, 60); SET_E(2, EV_TOKUSEI_DISABLE, 61); SET_E(3, EV_ACTPROC_END, 62); SET_E(4, EV_TURNCHECK_DONE, 63); break;
        case 41: n = 5; SET_E(0, EV_MEMBER_IN_EVO, 54); SET_E(1, EV_TURNCHECK_DONE, 55); SET_E(2, EV_ADDSICK_CHECKFAIL, 56); SET_E(3, EV_ADDSICK_FAILED, 57); SET_E(4, EV_CHECK_INEMURI, 58); break;
        case 42: n = 2; SET_E(0, EV_MEMBER_IN_EVO, 52); SET_E(1, EV_TURNCHECK_DONE, 53); break;
        default: return 0;
    }
    void *t = inc_make_table_multi(n, ids, descs);
    g_wz_tables[idx] = t;
    return t;
}

#define DEF_WZ_ADD(n) C6 static void *wz_add_##n(void) { return inc_get_table(n); }
DEF_WZ_ADD(0) DEF_WZ_ADD(1) DEF_WZ_ADD(2) DEF_WZ_ADD(3) DEF_WZ_ADD(4)
DEF_WZ_ADD(5) DEF_WZ_ADD(6) DEF_WZ_ADD(7) DEF_WZ_ADD(8) DEF_WZ_ADD(9)
DEF_WZ_ADD(10) DEF_WZ_ADD(11) DEF_WZ_ADD(12) DEF_WZ_ADD(13) DEF_WZ_ADD(14)
DEF_WZ_ADD(15) DEF_WZ_ADD(16) DEF_WZ_ADD(17) DEF_WZ_ADD(18) DEF_WZ_ADD(19)
DEF_WZ_ADD(20) DEF_WZ_ADD(21) DEF_WZ_ADD(22) DEF_WZ_ADD(23) DEF_WZ_ADD(24)
DEF_WZ_ADD(25) DEF_WZ_ADD(26) DEF_WZ_ADD(27) DEF_WZ_ADD(28) DEF_WZ_ADD(29)
DEF_WZ_ADD(30) DEF_WZ_ADD(31) DEF_WZ_ADD(32) DEF_WZ_ADD(33) DEF_WZ_ADD(34)
DEF_WZ_ADD(35) DEF_WZ_ADD(36) DEF_WZ_ADD(37) DEF_WZ_ADD(38)

static const i32 g_wz_move_ids[39] C9 = {
    M_RETURN, M_FRUSTRATION, M_SONICBOOM, M_DRAGONRAGE, M_PSYWAVE, M_MAGNITUDE,
    M_SPIDERWEB, M_SILVERWIND, M_OMINOUSWIND, M_JUMPKICK, M_SKYUPPERCUT,
    M_MUDSPORT, M_WATERSPORT, M_LUCKYCHANT, M_ROTOTILLER, M_SYNCHRONOISE,
    M_PUNISHMENT, M_TRUMPCARD, M_REFRESH, M_MIRRORMOVE, M_CAPTIVATE,
    M_CHIPAWAY, M_ICEBALL, M_WRINGOUT, M_NIGHTMARE, M_FLAMEBURST, M_RAGE,
    M_ASSIST, M_BESTOW, M_BIDE, M_CAMOUFLAGE, M_MEFIRST, M_NATURALGIFT,
    M_PURSUIT, M_SECRETPOWER, M_SKYDROP, M_SMELLINGSALTS, M_SNATCH, M_WAKEUPSLAP
};

C6 void *mnu_inc_waza_newarray(void *klass, i32 size) {
    void *arr = codegen_array_new(klass, size);
    inc_init_templates();
    if (!arr || !g_tpl_ok) return arr;
    void *hgf_klass = inc_cell(0x2fcedd8);
    void *kw = inc_cell(0x2f610c60);
    if (!hgf_klass || !kw) return arr;
    for (i32 i = 0; i < 39; i++) {
        void *mi_add = 0;
        const char *alias = inc_alias_add_name(i);
        if (alias) mi_add = il2cpp_class_get_method_from_name(kw, alias, 0);
        else {
            void *fn = inc_add_fn(i);
            if (fn) mi_add = inc_mi_make(g_tpl_add, fn);
        }
        if (!mi_add) continue;
        void *del = codegen_new(hgf_klass);
        if (!del) continue;
        waza_handlergetfunc_ctor(del, 0, mi_add);
        char *slot = (char *)arr + 0x20 + (310 + i) * 16;
        *(i32 *)slot = g_wz_move_ids[i];
        *(void **)(slot + 8) = del;
    }
    __android_log_print(4, "BDPHook", "waza table hooked size=%d", size);
    return arr;
}
// ===== Handler callbacks =====
C7 static void h_return(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    void *bpp = common_getpokeparam(args, pokeID, 0);
    i32 power = (btl_getfriendship(bpp, 0) * 2) / 5;
    if (power < 1) power = 1;
    common_rewriteeventvar(args, L_WAZA_POWER, power, 0);
}
C7 static void h_frustration(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    void *bpp = common_getpokeparam(args, pokeID, 0);
    i32 power = ((255 - btl_getfriendship(bpp, 0)) * 2) / 5;
    if (power < 1) power = 1;
    common_rewriteeventvar(args, L_WAZA_POWER, power, 0);
}
C7 static void h_sonicboom(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    common_rewriteeventvar(args, L_FIX_DAMAGE_FLAG, 1, 0);
    common_rewriteeventvar(args, L_FIX_DAMAGE, 20, 0);
}
C7 static void h_dragonrage(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    common_rewriteeventvar(args, L_FIX_DAMAGE_FLAG, 1, 0);
    common_rewriteeventvar(args, L_FIX_DAMAGE, 40, 0);
}
C7 static void h_psywave(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    common_rewriteeventvar(args, L_FIX_DAMAGE_FLAG, 1, 0);
    void *bpp = common_getpokeparam(args, pokeID, 0);
    i32 level = btl_getvalue(bpp, 17, 0) & 0xffff;
    i32 dmg = (calc_randrange(50, 150, 0) * level) / 100;
    common_rewriteeventvar(args, L_FIX_DAMAGE, dmg, 0);
}
C7 static void h_magnitude(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    i32 r = calc_getrand(20, 0);
    i32 power;
    if (r < 1) power = 10;
    else if (r < 3) power = 30;
    else if (r < 7) power = 50;
    else if (r < 13) power = 70;
    else if (r < 17) power = 90;
    else if (r < 19) power = 110;
    else power = 150;
    common_rewriteeventvar(args, L_WAZA_POWER, power, 0);
}
C7 static void h_mudsport(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    if (!h_add_field_effect(args, pokeID, 10, 5, 1, 131)) return;
    common_rewriteeventvar(args, L_SUCCESS_FLAG, 1, 0);
}
C7 static void h_watersport(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    if (!h_add_field_effect(args, pokeID, 11, 5, 1, 129)) return;
    common_rewriteeventvar(args, L_SUCCESS_FLAG, 1, 0);
}
C7 static void h_luckychant(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    u8 pid = pokeID;
    u64 cont = sickcont_maketurn(pokeID, 5, 0);
    i32 side = common_pokeidtos(args, &pid, 0);
    if (!waza_sideeffectstdmsg(args, &pid, side, 5, &cont, 165, 0)) return;
    common_rewriteeventvar(args, L_SUCCESS_FLAG, 1, 0);
}
C7 static void h_rototiller(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    u8 target = (u8)common_geteventvar(args, L_POKEID_DEF, 0);
    void *bpp = common_getpokeparam(args, target, 0);
    if (field_isgroundeffective(args, target, 0) && bpp && btl_ismatchtype(bpp, 11, 0)) return;
    common_rewriteeventvar(args, L_NOEFFECT_FLAG, 1, 0);
}
C7 static void h_synchronoise(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    u8 t1 = 18, t2 = 18, tex = 18;
    void *bpp = common_getpokeparam(args, pokeID, 0);
    i32 pair = btl_getpoketype(bpp, 0);
    poketype_split(pair, &t1, &t2, &tex);
    void *def = common_getpokeparam(args, common_geteventvar(args, L_POKEID_DEF, 0), 0);
    if (!def) return;
    if ((t1 != 18 && btl_ismatchtype(def, t1, 0)) ||
        (t2 != 18 && btl_ismatchtype(def, t2, 0)) ||
        (tex != 18 && btl_ismatchtype(def, tex, 0))) return;
    common_rewriteeventvar(args, L_NOEFFECT_FLAG, 1, 0);
}
C7 static void h_punishment(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    void *bpp = common_getpokeparam(args, common_geteventvar(args, L_POKEID_DEF, 0), 0);
    if (!bpp) return;
    i32 ranks = 0;
    for (i32 i = 1; i <= 7; i++) {
        i32 rank = btl_getvalue(bpp, i, 0) - 6;
        if (rank > 0) ranks += rank;
    }
    i32 power = 60 + ranks * 20;
    if (power > 200) power = 200;
    common_rewriteeventvar(args, L_WAZA_POWER, power, 0);
}
C7 static void h_trumpcard(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    void *bpp = common_getpokeparam(args, pokeID, 0);
    i32 wazaId = common_geteventvar(args, L_WAZAID, 0);
    i32 idx = btl_wazasearchidx(bpp, wazaId, 0) & 0xff;
    if (idx == 4) return;
    i32 pp = btl_wazagetpp(bpp, idx, 0) & 0xffff;
    i32 power;
    if (pp == 0) power = 200;
    else if (pp == 1) power = 80;
    else if (pp == 2) power = 60;
    else if (pp == 3) power = 50;
    else power = 40;
    common_rewriteeventvar(args, L_WAZA_POWER, power, 0);
}
C7 static void h_refresh(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    i32 sick = common_checkpokesick(args, pokeID, 0);
    if (sick == 1 || sick == 4 || sick == 5) {
        h_cure_sick(args, pokeID, 45, pokeID);
        common_rewriteeventvar(args, L_SUCCESS_FLAG, 1, 0);
    } else {
        common_rewriteeventvar(args, L_GEN_FLAG, 1, 0);
    }
}
C7 static void h_mirrormove(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    u8 targetPos = (u8)common_geteventvar(args, L_POKEPOS_ORG, 0);
    u8 targetID = (u8)common_getfrontpokeid(args, &targetPos, 0);
    if (targetID == 31) return;
    void *bpp = common_getpokeparam(args, targetID, 0);
    if (!bpp) return;
    i32 targetWaza = *(i32 *)((char *)bpp + 0x4c);
    if (targetWaza == 0) return;
    if (!waza_getflag(targetWaza, 6, 0)) return;
    common_rewriteeventvar(args, L_WAZAID, targetWaza, 0);
    common_rewriteeventvar(args, L_POKEPOS, targetPos, 0);
}
C7 static void h_nightmare(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    if (common_geteventvar(args, L_SICKID, 0) != 9) return;
    void *bpp = common_getpokeparam(args, common_geteventvar(args, L_POKEID_DEF, 0), 0);
    if (!bpp) return;
    if (btl_checknemuri(bpp, 0, 0) && !btl_checksick(bpp, 9, 0)) return;
    common_rewriteeventvar(args, L_FAIL_FLAG, 1, 0);
}
C10 static void h_flameburst(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    i32 targetCount = common_geteventvar(args, L_TARGET_POKECNT, 0) & 0xff;
    for (i32 i = 0; i < targetCount; i++) {
        u8 target = (u8)common_geteventvar(args, L_POKEID_TARGET1 + i, 0);
        for (i32 j = 0; j < 4; j++) {
            if (j == (i32)target) continue;
            void *bpp = common_getpokeparam(args, j, 0);
            if (!bpp) continue;
            if (common_isfriendpokeid(args, target, j, 0)) {
                i32 dmg = calc_quotmaxhp(bpp, 16, 1, 0);
                h_damage(args, pokeID, (u8)j, dmg, 0, 0, 2, 1498);
            }
        }
    }
}
C10 static void h_rage_call(void **args, u8 pokeID) {
    if (common_getworkvalue(args, 6, 0) == 0) return;
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    common_setworkvalue(args, 6, 0, 0);
}
C10 static void h_rage_exec(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    if (common_geteventvar(args, L_WAZAID, 0) != M_RAGE) return;
    common_setworkvalue(args, 6, 1, 0);
}
C10 static void h_rage_dmg(void **args, u8 pokeID) {
    if (common_getworkvalue(args, 6, 0) == 0) return;
    if (common_checkshowdown(args, 0)) return;
    if (common_geteventvar(args, L_POKEID_DEF, 0) != (i32)pokeID) return;
    if (common_geteventvar(args, L_MIGAWARI_FLAG, 0)) return;
    h_rank_effect(args, pokeID, pokeID, 1, 1, 0, 0, 1, 0);
}
C10 static void h_rage_out(void **args, u8 pokeID) {
    if (common_getworkvalue(args, 6, 0) == 0) return;
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    common_setworkvalue(args, 6, 0, 0);
}
C10 static void h_assist(void **args, u8 pokeID) {
    static const i32 uncallable[49] C9 = {
        661, 690, 562, 516, 340, 606, 448, 509, 383, 68, 343, 194, 197, 91, 291,
        509, 203, 364, 19, 264, 266, 270, 607, 588, 561, 382, 118, 102, 243, 119,
        267, 566, 182, 476, 46, 467, 704, 166, 507, 214, 289, 596, 671, 165, 415,
        168, 144, 271, 18
    };
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    i32 cands[20];
    i32 nc = 0;
    void *party = common_getpartydata(args, pokeID, 0);
    if (!party) return;
    i32 members = *(u8 *)((char *)party + 0x18);
    for (i32 i = 0; i < members && i < 6; i++) {
        void *bpp = btlparty_getmemberconst(party, i, 0);
        if (!bpp) continue;
        if ((btl_getid(bpp, 0) & 0xff) == (i32)pokeID) continue;
        i32 wcnt = *(u8 *)((char *)bpp + 0x3c);
        for (i32 j = 0; j < wcnt && j < 4; j++) {
            i32 w = btl_wazagetid(bpp, j, 0);
            i32 ok = 1;
            for (i32 k = 0; k < 49; k++) if (uncallable[k] == w) { ok = 0; break; }
            if (ok && nc < 20) cands[nc++] = w;
        }
    }
    if (nc == 0) return;
    i32 targetWaza = cands[calc_getrand(nc, 0) % nc];
    common_rewriteeventvar(args, L_WAZAID, targetWaza, 0);
    common_rewriteeventvar(args, L_POKEPOS, common_decidewazatargetauto(args, pokeID, targetWaza, 0), 0);
}
C10 static void h_bestow(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!bpp) return;
    i32 item = btl_getitem(bpp, 0) & 0xffff;
    if (item == 0) return;
    u8 target = (u8)common_geteventvar(args, L_POKEID_TARGET1, 0);
    void *tbpp = common_getpokeparam(args, target, 0);
    if (!tbpp) return;
    if ((btl_getitem(tbpp, 0) & 0xffff) != 0) return;
    if (calc_itemismail(item, 0)) return;
    if (common_checkunbreakable(btl_getmonsno(tbpp, 0) & 0xffff, item, 0)) return;
    if (common_checkunbreakable(btl_getmonsno(bpp, 0) & 0xffff, item, 0)) return;
    void *d = inc_new_desc(0x2fc0df0, 0x173430c);
    if (!d) return;
    *(u8 *)((char *)d + 0x10) = pokeID;
    *(u8 *)((char *)d + 0x11) = target;
    void *msg = *(void **)((char *)d + 0x18);
    inc_str_setup(msg, 2, 1506);
    inc_str_addarg(msg, pokeID);
    inc_str_addarg(msg, target);
    inc_str_addarg(msg, item);
    if (!common_swapitem(args, &d, 0)) return;
    common_rewriteeventvar(args, L_SUCCESS_FLAG, 1, 0);
}
C10 static void h_bide_delay(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    if (common_getworkvalue(args, 0, 0) >= 2) return;
    common_rewriteeventvar(args, L_GEN_FLAG, 1, 0);
    common_rewriteeventvar(args, L_SUCCESS_FLAG, 1, 0);
}
C10 static void h_bide_check3(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    if (common_getworkvalue(args, 0, 0) < 2) return;
    if (common_getworkvalue(args, 1, 0) > 0) return;
    common_rewriteeventvar(args, L_FAIL_CAUSE, 39, 0);
}
C10 static void h_bide_call(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!bpp) return;
    if (btl_checksick(bpp, 26, 0)) return;
    if (btl_checknemuri(bpp, 0, 0)) return;
    if (common_getworkvalue(args, 6, 0)) return;
    u64 cont = sickcont_maketurnparam(pokeID, 3, common_getsubid(args, 0) & 0xffff, 0);
    h_add_sick(args, pokeID, pokeID, 26, cont);
    common_setworkvalue(args, 6, 1, 0);
    common_setworkvalue(args, 0, 0, 0);
    common_setworkvalue(args, 1, 0, 0);
    common_setworkvalue(args, 2, 31, 0);
}
C10 static void h_bide_target(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    common_rewriteeventvar(args, L_POKEID_DEF, common_getworkvalue(args, 2, 0), 0);
}
C10 static void h_bide_dmgproc(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    common_rewriteeventvar(args, L_FIX_DAMAGE_FLAG, 1, 0);
    common_rewriteeventvar(args, L_FIX_DAMAGE, common_getworkvalue(args, 1, 0) * 2, 0);
    waza_common_korogaru_unlock(args, pokeID, 0);
}
C10 static void h_bide_dmgreaction(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_DEF, 0) != (i32)pokeID) return;
    if (!common_getworkvalue(args, 6, 0)) return;
    common_setworkvalue(args, 1, common_getworkvalue(args, 1, 0) + common_geteventvar(args, L_DAMAGE, 0), 0);
    common_setworkvalue(args, 2, common_geteventvar(args, L_POKEID_ATK, 0), 0);
}
C10 static void h_bide_turnend(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    if (!common_getworkvalue(args, 6, 0)) return;
    i32 turn = common_getworkvalue(args, 0, 0) + 1;
    common_setworkvalue(args, 0, turn, 0);
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (turn < 3 && bpp && !btl_checknemuri(bpp, 0, 0)) return;
    common_setworkvalue(args, 0, 0, 0);
    common_setworkvalue(args, 1, 0, 0);
    waza_common_korogaru_unlock(args, pokeID, 0);
}
C10 static void h_camouflage(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    i32 g = common_getground(args, 0);
    i32 type = 0;
    if (g == 1) type = 11;
    else if (g == 2) type = 17;
    else if (g == 3) type = 12;
    else if (g == 4) type = 13;
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!bpp) return;
    if (btl_ismatchtype(bpp, type, 0)) return;
    i32 pair = poketype_makepure(type);
    if (!h_change_type(args, pokeID, pair, 0, 0, 0, 0)) return;
    common_rewriteeventvar(args, L_SUCCESS_FLAG, 1, 0);
}
C10 static void h_mefirst_req(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    u8 targetPos = (u8)common_geteventvar(args, L_POKEPOS_ORG, 0);
    u8 targetID = (u8)common_getfrontpokeid(args, &targetPos, 0);
    if (targetID != 31) {
        void *bpp = common_getpokeparam(args, targetID, 0);
        if (bpp && !btl_turnflagget(bpp, 3, 0)) {
            void *action = common_searchbypokeid(args, targetID, 1, 1, 0);
            if (action) {
                i32 w = pokeaction_getwazaid(action, 0);
                if (w != 0 && waza_isdamage(w, 0) && !tables_issakidori(w, 0)) {
                    common_rewriteeventvar(args, L_WAZAID, w, 0);
                    common_rewriteeventvar(args, L_POKEPOS, targetPos, 0);
                    return;
                }
            }
        }
    }
    common_rewriteeventvar(args, L_FAIL_FLAG, 1, 0);
}
C10 static void h_mefirst_power(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    common_rewriteeventvar(args, L_WAZA_POWER_RATIO, 6144, 0);
}
C10 static void h_natural_check(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!bpp) return;
    i32 item = btl_getitem(bpp, 0) & 0xffff;
    void *data = item ? itemwork_getitemdata(item, 0) : 0;
    i32 ok = data && (*(u8 *)((char *)data + 0x24) != 31);
    if (!ok || !common_checkitemusable(args, pokeID, 0))
        common_rewritefailcause(args, 39, 0);
}
C10 static void h_natural_done(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!bpp) return;
    if ((btl_getitem(bpp, 0) & 0xffff) == 0) return;
    h_consume_item(args, pokeID, 1, 1);
}
C10 static void h_natural_param(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    if (!common_checkitemusable(args, pokeID, 0)) return;
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!bpp) return;
    void *data = itemwork_getitemdata(btl_getitem(bpp, 0) & 0xffff, 0);
    if (!data) return;
    i32 t = *(u8 *)((char *)data + 0x24);
    if (t == 31) return;
    common_rewriteeventvar(args, L_WAZA_TYPE, t, 0);
}
C10 static void h_natural_power(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!bpp) return;
    void *data = itemwork_getitemdata(btl_getitem(bpp, 0) & 0xffff, 0);
    if (!data) return;
    common_rewriteeventvar(args, L_WAZA_POWER, *(u8 *)((char *)data + 0x23), 0);
}
// ===== C8 handlers: Pursuit, Secret Power, Sky Drop, Smelling Salts, Snatch, Wake-Up Slap =====
C8 static void h_pursuit_exe(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    if (!common_geteventvar(args, L_OIUTI_FLAG, 0)) return;
    common_setworkvalue(args, 0, 1, 0);
}
C8 static void h_pursuit_cancel(void **args, u8 pokeID) {
    if (!common_getworkvalue(args, 0, 0)) return;
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    common_rewriteeventvar(args, L_GEN_FLAG, 1, 0);
}
C8 static void h_pursuit_power(void **args, u8 pokeID) {
    if (!common_getworkvalue(args, 0, 0)) return;
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    i32 p = common_geteventvar(args, L_WAZA_POWER, 0) * 2;
    common_rewriteeventvar(args, L_WAZA_POWER, p, 0);
}
C8 static i32 secret_move(void **args) {
    i32 g = common_getground(args, 0);
    if (g == 1) return 302;  // Needle Arm
    if (g == 2) return 584;  // Fairy Wind
    if (g == 3) return 84;   // Thunder Shock
    if (g == 4) return 93;   // Confusion
    return 255;              // default -> paralysis
}
C8 static void secret_addsick(void **args, u8 defender, i32 sick, i32 percent) {
    if (!calc_isoccurper(percent, 0)) return;
    i32 cause = common_geteventvar(args, L_POKEID_ATK, 0) & 0xff;
    u64 cont = calc_makedefaultsickcont(sick, cause, 0, 0);
    h_add_sick(args, (u8)cause, defender, sick, cont);
}
C8 static void secret_rank(void **args, u8 defender, i32 rankType, i32 percent) {
    if (!calc_isoccurper(percent, 0)) return;
    i32 cause = common_geteventvar(args, L_POKEID_ATK, 0) & 0xff;
    h_rank_effect(args, (u8)cause, defender, rankType, -1, 0, 0, 0, 1);
}
C8 static void secret_shrink(void **args, u8 defender, i32 arg, i32 percent) {
    (void)arg;
    h_shrink(args, defender, percent);
}
C8 static void h_secretpower(void **args, u8 pokeID) {
    if (common_checkshowdown(args, 0)) return;
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    i32 mv = secret_move(args);
    i32 kind = 0; // 0 addsick, 1 rank, 2 shrink
    i32 arg = 1;  // default paralysis
    if (mv == 255 || mv == 84) { kind = 0; arg = 1; } // Spit Up/Thunder Shock
    else if (mv == 88 || mv == 425) { kind = 2; arg = 0; } // Rock Throw/Shadow Sneak
    else if (mv == 189) { kind = 1; arg = 6; } // Mud-Slap HIT
    else if (mv == 352) { kind = 1; arg = 1; } // Water Pulse ATTACK
    else if (mv == 420) { kind = 0; arg = 3; } // Ice Shard KOORI
    else if (mv == 510) { kind = 0; arg = 4; } // Incinerate YAKEDO
    else if (mv == 149) { kind = 1; arg = 2; } // Psywave DEFENCE
    else if (mv == 302) { kind = 0; arg = 2; } // Needle Arm NEMURI
    else if (mv == 584) { kind = 1; arg = 3; } // Fairy Wind SP_ATTACK
    else if (mv == 93) { kind = 1; arg = 5; } // Confusion AGILITY
    i32 percent = waza_getsickper(M_SECRETPOWER, 0);
    i32 targetCount = common_geteventvar(args, L_TARGET_POKECNT, 0) & 0xff;
    for (i32 i = 0; i < targetCount; i++) {
        u8 target = (u8)common_geteventvar(args, L_POKEID_TARGET1 + i, 0);
        if (kind == 0) secret_addsick(args, target, arg, percent);
        else if (kind == 1) secret_rank(args, target, arg, percent);
        else secret_shrink(args, target, arg, percent);
    }
}
static unsigned char g_ff_desc[0x40];
C8 static void h_skydrop_tame(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    for (i32 i = 0; i < 0x30; i++) g_ff_desc[i] = 0;
    g_ff_desc[0x10] = pokeID;
    g_ff_desc[0x11] = (u8)common_geteventvar(args, L_POKEID_DEF, 0);
    void *wp = codegen_new(inc_cell(0x2f39290));
    if (wp) ((void (*)(void *, void *))0x15d5720)(wp, 0);
    i32 wazaID = common_getsubid(args, 0) & 0xffff;
    void *args_obj = *args;
    void *sc = args_obj ? *(void **)((char *)args_obj + 0x30) : 0;
    void *el = 0;
    if (sc) {
        void *ff = *(void **)((char *)sc + 0x330);
        if (ff) el = *(void **)((char *)ff + 0x40);
    }
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (el && wp) eventlauncher_getwazaparam(el, wazaID, wazaID, wazaID, 0, bpp, wp, 0);
    *(void **)(g_ff_desc + 0x18) = wp;
    void *dptr = g_ff_desc;
    if (!common_freefallstart(args, &dptr, 0)) common_rewriteeventvar(args, L_FAIL_FLAG, 1, 0);
}
C8 static void h_skydrop_noeffect(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    void *def = common_getpokeparam(args, common_geteventvar(args, L_POKEID_DEF, 0), 0);
    if (!def || !btl_ismatchtype(def, 2, 0)) return;
    common_rewriteeventvar(args, L_NOEFFECT_FLAG, 1, 0);
}
C8 static void h_skydrop_exe(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    void *d = inc_new_desc(0x2fc9758, 0x172cb40);
    if (!d) return;
    *(void **)((char *)d + 0x10) = common_getpokeparam(args, pokeID, 0);
    *(u8 *)((char *)d + 0x18) = 1;
    *(u8 *)((char *)d + 0x19) = 1;
    common_freefallrelease(args, &d, 0);
}
C8 static void h_smelling_power(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    void *bpp = common_getpokeparam(args, common_geteventvar(args, L_POKEID_DEF, 0), 0);
    if (!bpp || !btl_checksick(bpp, 1, 0)) return;
    common_muleventvar(args, L_WAZA_POWER_RATIO, 8192, 0);
    common_setworkvalue(args, 0, 1, 0);
}
C8 static void h_smelling_dmg(void **args, u8 pokeID) {
    if (common_checkshowdown(args, 0)) return;
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    if (!common_getworkvalue(args, 0, 0)) return;
    i32 targetCount = common_geteventvar(args, L_TARGET_POKECNT, 0) & 0xff;
    for (i32 i = 0; i < targetCount; i++) {
        u8 target = (u8)common_geteventvar(args, L_POKEID_TARGET1 + i, 0);
        h_cure_sick(args, pokeID, 1, target);
    }
}
C8 static void h_wakeup_power(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    void *bpp = common_getpokeparam(args, common_geteventvar(args, L_POKEID_DEF, 0), 0);
    if (!bpp || !btl_checknemuri(bpp, 1, 0)) return;
    common_muleventvar(args, L_WAZA_POWER_RATIO, 8192, 0);
    common_setworkvalue(args, 0, 1, 0);
}
C8 static void h_wakeup_dmg(void **args, u8 pokeID) {
    if (common_checkshowdown(args, 0)) return;
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    if (!common_getworkvalue(args, 0, 0)) return;
    i32 targetCount = common_geteventvar(args, L_TARGET_POKECNT, 0) & 0xff;
    for (i32 i = 0; i < targetCount; i++) {
        u8 target = (u8)common_geteventvar(args, L_POKEID_TARGET1 + i, 0);
        h_cure_sick(args, pokeID, 2, target);
    }
}
C8 static void snatch_remove(void **args, u8 pokeID) {
    void *args_obj = *args;
    void *es = args_obj ? *(void **)((char *)args_obj + 0x40) : 0;
    if (es) waza_removehandlerforce(es, pokeID, common_getsubid(args, 0), 0);
}
C8 static void h_snatch_rob(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) == (i32)pokeID) return;
    if (common_geteventvar(args, L_POKEID, 0) != 31) return;
    if (!waza_getflag(common_geteventvar(args, L_WAZAID, 0), 5, 0)) return;
    common_rewriteeventvar(args, L_POKEID, pokeID, 0);
    common_rewriteeventvar(args, L_POKEID_DEF, pokeID, 0);
    common_setworkvalue(args, 6, 0, 0);
    snatch_remove(args, pokeID);
}
C8 static void h_snatch_turnend(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    common_setworkvalue(args, 6, 0, 0);
    snatch_remove(args, pokeID);
}
C8 static void h_snatch_uncat(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    common_setworkvalue(args, 6, 1, 0);
    common_rewriteeventvar(args, L_SUCCESS_FLAG, 1, 0);
}

// ===== Pursuit interrupt + Thief replacement =====
C8 static void inc_pursuit_interrupt(void *section, void *action, i32 targetPokeID) {
    if (section_checkencore(section, action, 0) != 0) return;
    void *ad = *(void **)((char *)action + 0x38);
    if (ad) *(u8 *)((char *)ad + 0x14) = 1;
    void *apf = *(void **)((char *)action + 0x20);
    if (apf) *(u8 *)((char *)apf + 0x10) = (u8)section_getpokepos(section, (u8)targetPokeID, 0);
    void *sc = *(void **)((char *)section + 0x68);
    if (sc) {
        void *ia = *(void **)((char *)sc + 0x4a8);
        if (ia) interrupt_processaction(ia, action, 0);
    }
}
C8 static void inc_pursuit_process(void *section, void *container, void *thisAction) {
    i32 cat = *(i32 *)((char *)thisAction + 0x18);
    i32 isTarget = (cat == 3);
    i32 isFight = (cat == 1);
    if (!isTarget && isFight) {
        void *papf = *(void **)((char *)thisAction + 0x20);
        if (papf) {
            i32 w = *(i32 *)((char *)papf + 0x14);
            if (w == 369 || w == 521 || w == 575 || w == 812) isTarget = 1;
        }
    }
    if (!isTarget) return;
    void *bpp = *(void **)((char *)thisAction + 0x10);
    if (!bpp) return;
    i32 thisID = btl_getid(bpp, 0) & 0xff;
    i32 count = *(u8 *)((char *)container + 0x18);
    void *actions = *(void **)((char *)container + 0x10);
    if (!actions) return;
    for (i32 i = 0; i < count; i++) {
        void *action = *(void **)((char *)actions + 0x20 + i * 8);
        if (!action) continue;
        if (*(u8 *)((char *)action + 0x45)) continue;
        if (*(i32 *)((char *)action + 0x18) != 1) continue;
        void *apf = *(void **)((char *)action + 0x20);
        if (!apf || *(i32 *)((char *)apf + 0x14) != M_PURSUIT) continue;
        void *abpp = *(void **)((char *)action + 0x10);
        if (!abpp) continue;
        i32 pokeID = btl_getid(abpp, 0) & 0xff;
        if (!isFight) {
            void *mm = *(void **)((char *)section + 0x10);
            if (mm && mainmodule_isfriendpokeid(mm, thisID, pokeID, 0)) continue;
        }
        if (isFight && (i32)(*(u8 *)((char *)apf + 0x11)) != thisID) continue;
        inc_pursuit_interrupt(section, action, thisID);
    }
}
C8 void mnu_inc_pa_execute(void *self, void *result, void **desc) {
    if (self && desc && *desc) {
        void *pa = *(void **)((char *)*desc + 0x10);
        if (pa) {
            void *container = *(void **)((char *)self + 0x50);
            if (container) inc_pursuit_process(self, container, pa);
        }
    }
    ((void (*)(void *, void *, void **))tramp_pa_execute)(self, result, desc);
}

C8 i32 mnu_inc_dorobou_check(void **args, u8 pokeID) {
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!bpp) return 0;
    i32 item = btl_getitem(bpp, 0) & 0xffff;
    if (common_getcompetitor(args, 0) != 0) {
        if (common_getworkvalue(args, 0, 0) != 0) return 0;
        return item == 0;
    }
    return 1;
}
C8 void mnu_inc_dorobou(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    if (!mnu_inc_dorobou_check(args, pokeID)) return;
    i32 targetPoke = common_geteventvar(args, L_POKEID_TARGET1, 0) & 0xff;
    if (targetPoke == 31) return;
    void *tp = common_getpokeparam(args, targetPoke, 0);
    if (!tp) return;
    i32 item = btl_getitem(tp, 0) & 0xffff;
    if (item == 0) return;
    if (common_checkcantsteal(args, pokeID, targetPoke, 0)) return;
    if (common_getcompetitor(args, 0) != 0) {
        void *d = inc_new_desc(0x2fc0df0, 0x173430c);
        if (!d) return;
        *(u8 *)((char *)d + 0x10) = pokeID;
        *(u8 *)((char *)d + 0x11) = (u8)targetPoke;
        *(u8 *)((char *)d + 0x12) = 1;
        void *msg = *(void **)((char *)d + 0x18);
        inc_str_setup(msg, 2, 1432);
        inc_str_addarg(msg, pokeID);
        inc_str_addarg(msg, targetPoke);
        inc_str_addarg(msg, item);
        if (common_swapitem(args, &d, 0)) h_set_effect_index(args, 1);
    } else {
        void *d = inc_new_desc(0x2fe1138, 0x1733620);
        if (!d) return;
        *(u8 *)((char *)d + 0x10) = pokeID;
        *(u8 *)((char *)d + 0x11) = (u8)targetPoke;
        *(u16 *)((char *)d + 0x12) = 0;
        void *msg = *(void **)((char *)d + 0x20);
        inc_str_setup(msg, 2, 1432);
        inc_str_addarg(msg, pokeID);
        inc_str_addarg(msg, targetPoke);
        inc_str_addarg(msg, item);
        if (common_setitem(args, &d, 0)) {
            if (itemwork_isadditem(item, 1, 0)) itemwork_additem(item, 1, 0);
        }
    }
}

__asm__(
".section .cave6,\"ax\",@progbits\n"
".global inc_wa_stub\n"
"inc_wa_stub:\n"
"  ldrb w2,[x23,#0x14]\n"
"  mov w1,#0x6e\n"
"  mov x3,xzr\n"
"  bl setconstvalue\n"
"  ldr x0,[x20,#0x18]\n"
"  ldrb w2,[x23,#0x15]\n"
"  mov w1,#0x6f\n"
"  mov x3,xzr\n"
"  bl setconstvalue\n"
"  b wa_ret\n"
);

// ===== Remaining ability handlers (Stance Change, Zen Mode, Shields Down, Schooling) =====
C11 static void inc_formchange(void **args, u8 pokeID, u8 nextForm, i32 persist, i32 displayAbility, i32 anim, i32 strType, i32 strID) {
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!bpp) return;
    if ((btl_getformno(bpp, 0) & 0xff) == (i32)nextForm) return;
    void *d = inc_new_desc(0x2f9b030, 0x1730330);
    if (!d) return;
    *(u8 *)((char *)d + 0x10) = pokeID;
    *(u8 *)((char *)d + 0x11) = nextForm;
    *(u8 *)((char *)d + 0x12) = (u8)persist;
    *(u8 *)((char *)d + 0x14) = (u8)displayAbility;
    *(u8 *)((char *)d + 0x15) = (u8)anim;
    void *msg = *(void **)((char *)d + 0x18);
    inc_str_setup(msg, strType, strID);
    inc_str_addarg(msg, pokeID);
    common_formchange(args, &d, 0);
}

C11 static void h_ab_stance(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID_ATK, 0) != (i32)pokeID) return;
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!bpp) return;
    if ((btl_getmonsno(bpp, 0) & 0xffff) != 681) return;
    i32 waza = common_geteventvar(args, L_WAZAID, 0);
    i32 nextForm;
    if (waza_isdamage(waza, 0)) nextForm = 1;
    else if (waza == 588) nextForm = 0;
    else return;
    if ((btl_getformno(bpp, 0) & 0xff) != nextForm) {
        i32 strID = nextForm == 0 ? 269 : 268;
        inc_formchange(args, pokeID, (u8)nextForm, 0, 1, 1, 1, strID);
    }
}

C11 static i32 ab_school_adjust(void **args, u8 pokeID, i32 display) {
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!bpp) return 0;
    void *core = *(void **)((char *)bpp + 0x10);
    i32 level = core ? *(u8 *)((char *)core + 0x2e) : 0;
    i32 hp = btl_getvalue(bpp, 13, 0);
    i32 quarter = calc_quotmaxhpzero(bpp, 4, 0, 0);
    i32 nextForm = (level >= 20 && hp > quarter) ? 1 : 0;
    if ((btl_getmonsno(bpp, 0) & 0xffff) != 746) return 0;
    if (btl_hensincheck(bpp, 0)) return 0;
    if ((btl_getformno(bpp, 0) & 0xff) == nextForm) return 0;
    i32 strID = nextForm == 0 ? 1868 : 1864;
    inc_formchange(args, pokeID, (u8)nextForm, 0, display, 1, 2, strID);
    return 1;
}
C11 static void h_ab_school_member(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    ab_school_adjust(args, pokeID, 1);
}
C11 static void h_ab_school_turn(void **args, u8 pokeID) { ab_school_adjust(args, pokeID, 1); }

C11 static i32 ab_is_meteor_minior(void *bpp) {
    if (!bpp) return 0;
    if ((btl_getmonsno(bpp, 0) & 0xffff) != 774) return 0;
    if (btl_hensincheck(bpp, 0)) return 0;
    i32 form = btl_getformno(bpp, 0) & 0xff;
    return form <= 6;
}
C11 static i32 ab_shields_adjust(void **args, u8 pokeID, i32 display) {
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!bpp) return 0;
    i32 form = btl_getformno(bpp, 0) & 0xff;
    i32 hp = btl_getvalue(bpp, 13, 0);
    i32 half = calc_quotmaxhpzero(bpp, 2, 0, 0);
    i32 isCore = hp <= half;
    i32 nextForm = form;
    if (form <= 13) {
        i32 base = form % 7;
        nextForm = isCore ? base + 7 : base;
    }
    if ((btl_getmonsno(bpp, 0) & 0xffff) != 774) return 0;
    if (btl_hensincheck(bpp, 0)) return 0;
    if (form == nextForm) return 0;
    i32 strID = nextForm >= 7 ? 361 : 360;
    inc_formchange(args, pokeID, (u8)nextForm, 0, display, 1, 1, strID);
    return 1;
}
C11 static void h_ab_shields_member(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    ab_shields_adjust(args, pokeID, 1);
}
C11 static void h_ab_shields_turn(void **args, u8 pokeID) { ab_shields_adjust(args, pokeID, 1); }
C11 static void h_ab_shields_sickcheck(void **args, u8 pokeID) {
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!ab_is_meteor_minior(bpp)) return;
    static const i32 sicks[6] = {1, 2, 3, 4, 5, 14};
    for (i32 i = 0; i < 6; i++) {
        i32 guarded = common_guardwazasick(args, pokeID, sicks[i], 0);
        common_setworkvalue(args, 0, guarded ? 1 : 0, 0);
        if (guarded) return;
    }
}
C11 static void h_ab_shields_sickfailed(void **args, u8 pokeID) {
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!ab_is_meteor_minior(bpp)) return;
    ((void (*)(void **, u8, void *))0x1114bec)(args, pokeID, 0);
}
C11 static void h_ab_shields_inemuri(void **args, u8 pokeID) {
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!ab_is_meteor_minior(bpp)) return;
    ((void (*)(void **, u8, void *))0x1113b14)(args, pokeID, 0);
}

C11 static i32 ab_zen_next_form(void *bpp, i32 hpCheck) {
    i32 form = btl_getformno(bpp, 0) & 0xff;
    i32 hp = btl_getvalue(bpp, 13, 0);
    i32 half = calc_quotmaxhpzero(bpp, 2, 0, 0);
    i32 isZen = !hpCheck || (hp <= half);
    if (form == 0 || form == 1) return isZen ? 1 : 0;
    if (form == 2 || form == 3) return isZen ? 3 : 2;
    return form;
}
C11 static i32 ab_zen_standard_form(void *bpp) {
    i32 form = btl_getformno(bpp, 0) & 0xff;
    if (form == 0 || form == 1) return 0;
    if (form == 2 || form == 3) return 2;
    return form;
}
C11 static i32 ab_zen_can_change(void *bpp, i32 nextForm) {
    if ((btl_getmonsno(bpp, 0) & 0xffff) != 555) return 0;
    if (btl_hensincheck(bpp, 0)) return 0;
    return (btl_getformno(bpp, 0) & 0xff) != nextForm;
}
C11 static i32 ab_zen_adjust(void **args, u8 pokeID, i32 display, i32 hpCheck) {
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!bpp) return 0;
    i32 nextForm = ab_zen_next_form(bpp, hpCheck);
    if (!ab_zen_can_change(bpp, nextForm)) return 0;
    i32 strID = (nextForm == 0 || nextForm == 2) ? 209 : 208;
    inc_formchange(args, pokeID, (u8)nextForm, 0, display, 1, 1, strID);
    return 1;
}
C11 static i32 ab_zen_disable(void **args, u8 pokeID) {
    void *bpp = common_getpokeparam(args, pokeID, 0);
    if (!bpp) return 0;
    i32 nextForm = ab_zen_standard_form(bpp);
    if (!ab_zen_can_change(bpp, nextForm)) return 0;
    inc_formchange(args, pokeID, (u8)nextForm, 0, 0, 1, 1, 209);
    return 1;
}
C11 static void h_ab_zen_member(void **args, u8 pokeID) {
    if (ab_zen_adjust(args, pokeID, 1, 0)) common_setworkvalue(args, 0, 1, 0);
}
C11 static void h_ab_zen_changeafter(void **args, u8 pokeID) {
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) h_ab_zen_member(args, pokeID);
}
C11 static void h_ab_zen_disable(void **args, u8 pokeID) {
    if (common_getworkvalue(args, 0, 0) == 0) return;
    if (common_geteventvar(args, L_POKEID, 0) != (i32)pokeID) return;
    ab_zen_disable(args, pokeID);
}
C11 static void h_ab_zen_actproc(void **args, u8 pokeID) {
    if (common_getworkvalue(args, 0, 0) == 0) return;
    ab_zen_adjust(args, pokeID, 1, 0);
}
C11 static void h_ab_zen_turn(void **args, u8 pokeID) {
    if (common_getworkvalue(args, 0, 0) == 0) return;
    ab_zen_adjust(args, pokeID, 1, 0);
}

C11 static void *ab_add_stance(void) { return inc_get_table(39); }
C11 static void *ab_add_zen(void) { return inc_get_table(40); }
C11 static void *ab_add_shields(void) { return inc_get_table(41); }
C11 static void *ab_add_school(void) { return inc_get_table(42); }

C11 void mnu_inc_extra_abilities(void *arr) {
    if (!arr) return;
    inc_init_templates();
    if (!g_tpl_ok) return;
    void *hgf_klass = inc_cell(0x2fc92a8);
    if (!hgf_klass) return;
    static const i32 abil_ids[4] = {176, 161, 197, 208};
    void *add_fns[4] = { (void *)&ab_add_stance, (void *)&ab_add_zen, (void *)&ab_add_shields, (void *)&ab_add_school };
    for (i32 i = 0; i < 4; i++) {
        void *mi_add = inc_mi_make(g_tpl_ability_add, add_fns[i]);
        if (!mi_add) continue;
        void *del = codegen_new(hgf_klass);
        if (!del) continue;
        handlergetfunc_ctor(del, 0, mi_add);
        char *slot = (char *)arr + 0x20 + (242 + i) * 16;
        *(i32 *)slot = abil_ids[i];
        *(void **)(slot + 8) = del;
    }
    __android_log_print(4, "BDPHook", "extra abilities hooked");
}
