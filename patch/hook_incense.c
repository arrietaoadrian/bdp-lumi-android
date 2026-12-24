// Incienso (Luminescent): menu en la maleta (IDs 114..120) y slots duales
// GBA para encuentros (get_DoubleSlot + sustitucion del slot de agua).

typedef int i32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;

extern int __android_log_print(int prio, const char *tag, const char *fmt, ...);
extern char mnu_cave_start[];
extern char tramp_b11[] __asm__("tramp_b11");
extern char tramp_setenc[] __asm__("tramp_setenc");
extern char tramp_checkfield[] __asm__("tramp_checkfield");
extern char tramp_usefield[] __asm__("tramp_usefield");
extern char tramp_canspray[] __asm__("tramp_canspray");
extern char tramp_isusespray[] __asm__("tramp_isusespray");
extern char tramp_initspec[] __asm__("tramp_initspec");
extern char tramp_collect[] __asm__("tramp_collect");
extern char tramp_lastproc[] __asm__("tramp_lastproc");
extern char tramp_getform[] __asm__("tramp_getform");
extern char tramp_psa_setup[] __asm__("tramp_psa_setup");
extern char tramp_psw_setup[] __asm__("tramp_psw_setup");
extern char tramp_wm_setup[] __asm__("tramp_wm_setup");
extern char tramp_box_setup[] __asm__("tramp_box_setup");
extern char tramp_bagreload[] __asm__("tramp_bagreload");
extern char tramp_prepara[] __asm__("tramp_prepara");
extern char tramp_setuptrainer[] __asm__("tramp_setuptrainer");
extern char tramp_ugcreate[] __asm__("tramp_ugcreate");
extern char tramp_ugpokedata[] __asm__("tramp_ugpokedata");
extern char tramp_resetscript[] __asm__("tramp_resetscript");
extern char tramp_escape[] __asm__("tramp_escape");
extern char tramp_bonk[] __asm__("tramp_bonk");
extern char tramp_surfend[] __asm__("tramp_surfend");
extern char tramp_runaway[] __asm__("tramp_runaway");
extern char tramp_swarmzone[] __asm__("tramp_swarmzone");
extern char tramp_onevententer[] __asm__("tramp_onevententer");
extern char tramp_fe_awake[] __asm__("tramp_fe_awake");

extern void *il2cpp_object_new(void *klass);
extern void *il2cpp_class_get_method_from_name(void *klass, const char *name, int argc);
extern void action_ctor(void *act, void *target, void *mi);
extern void *evc_evdm_inst(void);
extern i32 evc_playerwork_getint(i32 work);
extern void evc_playerwork_setint(i32 work, i32 val);

// Simbolos nuevos (defsym en build_hook.sh)
extern i32 iteminfo_get_id(void *item, void *mi);
extern i32 pw_getbool(i32 flag);
extern void pw_setbool(i32 flag, i32 val);
extern void evc_jumplabel(void *evdm, void *label, void *cb);
extern void *pmluse_get_instance(void);
extern unsigned long long pw_getitem(i32 itemno);
extern i32 core_checkwaza(void *core, i32 machineNo);
extern i32 core_havewaza(void *core, i32 wazaNo);
extern void hashset_add(void *hs, i32 value, void *mi);
extern void cbuf_ctor(void *obj, void *mi);
extern i32 core_is_training(void *core, i32 powerId, void *mi);
extern i32 core_get_talent(void *core, i32 powerId, void *mi);
extern i32 core_get_power(void *core, i32 powerId, void *mi);
extern i32 core_get_effort(void *core, i32 powerId, void *mi);
extern i32 core_get_hp(void *core, void *mi);
extern i32 core_get_maxhp(void *core, void *mi);
extern void *comp_get_gameobject(void *comp, void *mi);
extern i32 go_get_active(void *go, void *mi);
extern void go_setactive(void *go, i32 on, void *mi);
extern i32 transform_childcount(void *tr, void *mi);
extern void *transform_getchild(void *tr, i32 idx, void *mi);
extern i32 input_is_push(void *input, i32 btn, i32 b, void *mi);
extern void ui_text_setup(void *text, void *file, void *label, void *mi);
extern void digit_word(i32 idx, i32 val);
extern i32 core_get_mezapa(void *pk, void *mi);
extern i32 waza_gettype(i32 id, void *mi);
extern i32 itemwork_additem(i32 itemno, i32 num);
extern i32 random_range(i32 min, i32 max);
extern void *comp_get_transform(void *comp, void *mi);
extern void transform_setsibling(void *tr, i32 idx, void *mi);
extern void core_change_formno(void *param, i32 form, void *mi);
extern void flag_set(i32 flag, i32 val, void *mi);
extern i32 section_getrule(void *section, void *mi);
extern i32 section_getcompetitor(void *section, void *mi);
extern void *mainmodule_getbvs(void *mm);
extern i32 bvs_getturncount(void *bvs);
extern void *leaven_coro(void *mm, void *mi);
extern void evc_playerwork_setint(i32 work, i32 val);
extern void *pw_getparty(void);
extern i32 core_get_item(void *pk, void *mi);
extern i32 core_get_monsno(void *pk, void *mi);
extern i32 core_get_formno(void *pk, void *mi);
extern void *personal_getdata(i32 monsno, i32 formno, void *mi);
extern void core_setitem(void *pk, i32 item, void *mi);
extern i32 core_isegg(void *pk, i32 type);
extern i32 core_gettokusei(void *pk, void *mi);
extern void *party_getmember(void *party, i32 idx);
extern i32 pw_getzone(void);
extern void *gm_getfieldenc(i32 zoneId, void *mi);
extern void mnu_inc_extra_abilities(void *arr);
extern void setcommonparam(void *self, void *npc, void *entry);
extern i32 btl_getvalue(void *bpp, i32 valueId, void *mi);
extern i32 common_geteventvar(void **args, i32 label, void *mi);
extern void common_rewriteeventvar(void **args, i32 label, i32 val, void *mi);
extern void common_muleventvar(void **args, i32 label, i32 val, void *mi);
extern i32 waza_getflag(i32 waza, i32 flag, void *mi);
extern void *codegen_new(void *klass);
extern void *codegen_array_new(void *klass, i32 size);
extern void handlergetfunc_ctor(void *self, void *target, void *method);
extern void eventhandler_ctor(void *self, void *target, void *method);
extern void eventhandlertable_ctor(void *self, i32 eventId, void *handler);
extern void uibag_openctx(void *uiBag, void *ids, void *onSel, void *onClosed,
                          float px, float py, float x, float y, float z,
                          i32 w4, i32 w5);
extern void msgwin_open(void *ctrl, i32 msgType, void *label, i32 isWait,
                        i32 isBatch, void *onFinished, void *onClose, void *mi);
extern void msgwin_close(void *ctrl, void *mi);
extern void bag_reload(void *panel, i32 a, i32 b, void *mi);
extern void bag_setactive(void *panel, i32 on, void *mi);
extern void *str_alloc(i32 len, void *mi);

// Simbolos nuevos (defsym en build_hook.sh)
extern void *data_get_catalog(i32 monsno, i32 formno, i32 sex, i32 isRare, i32 isEgg, void *mi);
extern void *string_concat(void *a, void *b, void *mi);
extern void *string_format(void *fmt, void *arg, void *mi);
extern void *get_name_model(void *mgr, void *fileName, i32 label, void *mi);
extern void *em_get_active_player(void *mi);
extern void stop_cross_input(void *player, void *mi);
extern i32 evdm_jumplabel(void *self, void *label, void *cb, void *mi);

#define LINKED_CAVE_START 0x1561d14UL
#define WK_INCENSE_SLOT 495
#define ITEM_INCENSE_BURNER 1833
#define ITEM_INFINITE_REPEL 1835
#define FLAG_INFINITE_REPEL 2195
#define ACTION_CLASS_SLOT 0x2fc74f8UL
#define ACTION_CTX_CLASS_SLOT 0x2f90590UL

static void *inc_cell(u64 vaddr) {
    u64 base;
    __asm__ volatile(
        "adrp %0, mnu_cave_start\n"
        "add %0, %0, #:lo12:mnu_cave_start\n"
        : "=r"(base));
    base -= LINKED_CAVE_START;
    void **cell = *(void ***)(base + vaddr);
    return cell ? *cell : 0;
}

struct inc_ids {
    void *klass;
    void *monitor;
    void *bounds;
    i32 maxlen;
    i32 pad;
    i32 ids[8];
};

static struct inc_ids g_ids;
static u64 g_mi_sel[10];
static u64 g_mi_close[10];
static int g_mi_ready;

static void *inc_str(const char *s, i32 n) {
    void *str = str_alloc(n, 0);
    if (!str) return 0;
    char *dst = (char *)str + 0x14;
    for (i32 i = 0; i < n; i++) ((unsigned short *)dst)[i] = (unsigned char)s[i];
    return str;
}

static void inc_build_mi(void) {
    if (g_mi_ready) return;
    void *evdm = evc_evdm_inst();
    if (!evdm) return;
    void *tmpl = il2cpp_class_get_method_from_name(*(void **)evdm,
                                                   "<EvCmdCallWazaOmoidashiUi>b__1552_0", 2);
    if (!tmpl) {
        __android_log_print(4, "BDPHook", "incense: template mi not found");
        return;
    }
    for (int i = 0; i < 10; i++) {
        g_mi_sel[i] = ((u64 *)tmpl)[i];
        g_mi_close[i] = ((u64 *)tmpl)[i];
    }
    u64 cb;
    __asm__ volatile("adrp %0, mnu_inc_sel_cb\nadd %0, %0, #:lo12:mnu_inc_sel_cb" : "=r"(cb));
    g_mi_sel[0] = cb;
    __asm__ volatile("adrp %0, mnu_inc_close_cb\nadd %0, %0, #:lo12:mnu_inc_close_cb" : "=r"(cb));
    g_mi_close[0] = cb;
    g_mi_ready = 1;
}

static void *inc_action(u64 classSlot, void *target, void *mi) {
    void *klass = inc_cell(classSlot);
    if (!klass) return 0;
    void *obj = il2cpp_object_new(klass);
    if (!obj) return 0;
    action_ctor(obj, target, mi);
    return obj;
}

__attribute__((section(".text.inc_open")))
static void mnu_inc_open(void *uiBag, void *ctrl) {
    i32 slot = evc_playerwork_getint(WK_INCENSE_SLOT);
    i32 n = 0;
    if (slot != 0) g_ids.ids[n++] = 114;
    for (i32 i = 1; i <= 5; i++) {
        if (i == slot || !pw_getbool(2560 + i)) continue;
        g_ids.ids[n++] = 114 + i;
    }
    g_ids.ids[n++] = 120;
    g_ids.maxlen = n;
    void *onSel = inc_action(ACTION_CTX_CLASS_SLOT, uiBag, g_mi_sel);
    if (!onSel) {
        __android_log_print(4, "BDPHook", "incense: no onSel action");
        return;
    }
    uibag_openctx(uiBag, &g_ids, onSel, 0,
                  0.5f, 0.5f, 1040.0f, 360.0f, 0.0f, 0, 0);
    void *s368 = inc_str("SS_bag_368", 10);
    msgwin_open(ctrl, 0, s368, 0, 1, 0, 0, 0);
    __android_log_print(4, "BDPHook", "incense: menu slot=%d n=%d", slot, n);
}

__attribute__((section(".text.inc_repel")))
static void mnu_inc_repel(void *uiBag, void *ctrl) {
    i32 on = pw_getbool(FLAG_INFINITE_REPEL) ? 0 : 1;
    pw_setbool(FLAG_INFINITE_REPEL, on);
    void *label = inc_str(on ? "SS_bag_371" : "SS_bag_372", 10);
    void *act = inc_action(ACTION_CLASS_SLOT, uiBag, g_mi_close);
    if (label && act) msgwin_open(ctrl, 0, label, 1, 0, 0, act, 0);
    __android_log_print(4, "BDPHook", "repel: toggle %d", on);
}

__attribute__((section(".text.inc_sel_cb")))
void mnu_inc_sel_cb(void *uiBag, i32 menuId, void *mi) {
    (void)mi;
    void *ctrl = *(void **)((char *)uiBag + 0xd0);
    if (!ctrl) return;
    msgwin_close(ctrl, 0);
    void *label = 0;
    if (menuId == 114) {
        evc_playerwork_setint(WK_INCENSE_SLOT, 0);
        label = inc_str("SS_bag_369", 10);
    } else if (menuId >= 115 && menuId <= 119) {
        evc_playerwork_setint(WK_INCENSE_SLOT, menuId - 114);
        label = inc_str("SS_bag_370", 10);
    } else {
        __android_log_print(4, "BDPHook", "incense: cancel %d", menuId);
        return;
    }
    if (!label || !g_mi_ready) return;
    void *act = inc_action(ACTION_CLASS_SLOT, uiBag, g_mi_close);
    if (!act) return;
    msgwin_open(ctrl, 0, label, 1, 0, 0, act, 0);
    __android_log_print(4, "BDPHook", "incense: selected %d", menuId);
}

__attribute__((section(".text.inc_close_cb")))
void mnu_inc_close_cb(void *uiBag, void *mi) {
    (void)mi;
    void *panel = *(void **)((char *)uiBag + 0x70);
    if (!panel) return;
    bag_reload(panel, 0, 0, 0);
    bag_setactive(panel, 1, 0);
}

__attribute__((section(".text.inc_b11")))
void mnu_inc_b11(void *dc, void *mi) {
    void *locals1 = dc ? *(void **)((char *)dc + 0x18) : 0;
    void *item = locals1 ? *(void **)((char *)locals1 + 0x18) : 0;
    void *uiBag = locals1 ? *(void **)((char *)locals1 + 0x10) : 0;
    if (item && uiBag) {
        i32 id = iteminfo_get_id(item, 0) & 0xffff;
        if (id == ITEM_INCENSE_BURNER || id == ITEM_INFINITE_REPEL) {
            void *ctrl = *(void **)((char *)uiBag + 0xd0);
            if (ctrl) {
                inc_build_mi();
                if (g_mi_ready) {
                    if (id == ITEM_INCENSE_BURNER) mnu_inc_open(uiBag, ctrl);
                    else mnu_inc_repel(uiBag, ctrl);
                    return;
                }
            }
        }
    }
    ((void (*)(void *, void *))tramp_b11)(dc, mi);
}

// get_DoubleSlot(): devuelve WK_INCENSE_SLOT (1..5) para que el codigo base
// de encuentros aplique los slots GBA (gbaRuby..gbaLeaf).
__attribute__((section(".text.inc_doubleslot")))
i32 mnu_inc_doubleslot(void *mi) {
    (void)mi;
    return evc_playerwork_getint(WK_INCENSE_SLOT);
}

struct inc_ml { i32 mons; i32 lo; i32 hi; };
struct inc_fake {
    void *klass;
    void *monitor;
    void *bounds;
    i32 maxlen;
    i32 pad;
    struct inc_ml it[24];
};

// SetEncountData: para encuentros de agua (location==1) sustituye el slot 4
// por gbaDualSlot[2] del incienso activo (SetWaterGBASlots de exlaunch).
__attribute__((section(".text.inc_setenc")))
i32 mnu_inc_setenc(void *first, i32 rod, void *spa, void *inData,
                   i32 loc, i32 inTarget, void *out) {
    if (loc == 1 && inData) {
        i32 slot = evc_playerwork_getint(WK_INCENSE_SLOT);
        if (slot >= 1 && slot <= 5) {
            i32 max = *(i32 *)((char *)inData + 0x18);
            if (max > 4 && max <= 24) {
                void *fe = gm_getfieldenc(pw_getzone(), 0);
                if (fe) {
                    void *gba = *(void **)((char *)fe + 0x50 + slot * 8);
                    if (gba && *(i32 *)((char *)gba + 0x18) > 2) {
                        struct inc_fake tmp;
                        tmp.klass = 0; tmp.monitor = 0; tmp.bounds = 0;
                        tmp.maxlen = max; tmp.pad = 0;
                        struct inc_ml *src = (struct inc_ml *)((char *)inData + 0x20);
                        struct inc_ml *dst = (struct inc_ml *)((char *)gba + 0x20);
                        for (i32 i = 0; i < max; i++) tmp.it[i] = src[i];
                        tmp.it[4] = dst[2];
                        return ((i32 (*)(void *, i32, void *, void *, i32, i32, void *))tramp_setenc)(
                            first, rod, spa, &tmp, loc, inTarget, out);
                    }
                }
            }
        }
    }
    return ((i32 (*)(void *, i32, void *, void *, i32, i32, void *))tramp_setenc)(
        first, rod, spa, inData, loc, inTarget, out);
}

__attribute__((section(".text.inc_checkfield")))
i32 mnu_inc_checkfield(void *self, i32 itemno) {
    if ((itemno & 0xffff) == ITEM_INFINITE_REPEL) return 1;
    return ((i32 (*)(void *, i32))tramp_checkfield)(self, itemno);
}

__attribute__((section(".text.inc_usefield")))
void mnu_inc_usefield(void *self, i32 itemno) {
    if ((itemno & 0xffff) == ITEM_INFINITE_REPEL) {
        i32 on = pw_getbool(FLAG_INFINITE_REPEL) ? 0 : 1;
        pw_setbool(FLAG_INFINITE_REPEL, on);
        void *evdm = evc_evdm_inst();
        if (evdm) {
            void *label = inc_str("ev_keyitem_infiniterepel", 24);
            if (label) evc_jumplabel(evdm, label, 0);
        }
        return;
    }
    ((void (*)(void *, i32))tramp_usefield)(self, itemno);
}

__attribute__((section(".text.inc_canspray")))
i32 mnu_inc_canspray(void) {
    if (pw_getbool(FLAG_INFINITE_REPEL)) return 1;
    return ((i32 (*)(void))tramp_canspray)();
}

__attribute__((section(".text.inc_isusespray")))
i32 mnu_inc_isusespray(void *out) {
    i32 r = ((i32 (*)(void *))tramp_isusespray)(out);
    if (!r && pw_getbool(FLAG_INFINITE_REPEL)) return 1;
    return r;
}

// Shiny Rates Luminescent: InitialSpec.rareTryCount = 8 (1/512) en vez de 1.
__attribute__((section(".text.inc_initspec")))
void mnu_inc_initspec(void *spec) {
    ((void (*)(void *))tramp_initspec)(spec);
    if (spec) *(unsigned char *)((char *)spec + 0x45) = 8;
}

// Relearn TMs (Luminescent): anade a CollectRemindableWaza los movimientos de
// las MT que el jugador tiene en la maleta y el Pokemon puede aprender.
__attribute__((section(".text.inc_collect")))
void *mnu_inc_collect(void *core) {
    void *hs = ((void *(*)(void *))tramp_collect)(core);
    if (!hs || !core) return hs;
    void *pml = pmluse_get_instance();
    if (!pml) return hs;
    void *it = *(void **)((char *)pml + 0x40);
    if (!it) return hs;
    void *arr = *(void **)((char *)it + 0x20);
    if (!arr) return hs;
    i32 n = *(i32 *)((char *)arr + 0x18);
    void **items = (void **)((char *)arr + 0x20);
    void *mi = inc_cell(0x2fdae88);
    if (!mi) return hs;
    for (i32 i = 0; i < n; i++) {
        void *e = items[i];
        if (!e) continue;
        i32 itemNo = *(i32 *)((char *)e + 0x10);
        i32 machineNo = *(i32 *)((char *)e + 0x14);
        i32 wazaNo = *(i32 *)((char *)e + 0x18);
        if (!itemNo || !wazaNo) continue;
        if ((u32)pw_getitem(itemNo) == 0) continue;
        if (!core_checkwaza(core, machineNo)) continue;
        if (core_havewaza(core, wazaNo)) continue;
        hashset_add(hs, wazaNo, mi);
    }
    return hs;
}


// Formas regionales en encuentros: procesa monsNo empaquetado (species | form<<16)
// en EncountResult.Enemy y reparte la forma en karanaForm (baja) / alta para dobles.
__attribute__((section(".text.mnu_lastproc")))
void mnu_inc_lastproc(void **res, void *spa) {
    ((void (*)(void **, void *))tramp_lastproc)(res, spa);
    if (!res) return;
    void *e = *res;
    if (!e) return;
    void *enemy = *(void **)((char *)e + 0x18);
    if (!enemy) return;
    i32 n = *(i32 *)((char *)enemy + 0x18);
    i32 *items = (i32 *)((char *)enemy + 0x20);
    void *fp = spa ? *(void **)((char *)spa + 0x18) : 0;
    i32 fp0 = fp ? *(i32 *)((char *)fp + 0x20) : 0;
    for (i32 i = 0; i < n && i < 2; i++) {
        i32 full = items[i];
        i32 species = full & 0xffff;
        i32 form = (full >> 16) & 0xffff;
        if (species == 422 || species == 423) form = fp0 != 0;
        if (i == 0) {
            *(i32 *)((char *)e + 0x50) = form;
            items[0] = species;
        } else {
            i32 cur = *(i32 *)((char *)e + 0x50);
            *(i32 *)((char *)e + 0x50) = (cur & 0xffff) | (form << 16);
            items[1] = species;
        }
        if (species == 201 && spa) {
            *(i32 *)((char *)e + 0x54) = *(i32 *)((char *)spa + 0x20);
        }
    }
}

__attribute__((section(".text.inc_getform")))
i32 mnu_inc_getform(void *self, i32 mons, i32 karana, i32 anno) {
    if (mons == 422 || mons == 423) return karana != 0;
    if (mons == 201) return ((i32 (*)(void *, i32, i32, i32))tramp_getform)(self, mons, karana, anno);
    return karana & 0xffff;
}

__attribute__((section(".text.inc_getformhi")))
i32 mnu_inc_getform_hi(void *self, i32 mons, i32 karana, i32 anno) {
    if (mons == 422 || mons == 423) return karana != 0;
    if (mons == 201) return ((i32 (*)(void *, i32, i32, i32))tramp_getform)(self, mons, karana, anno);
    return (karana >> 16) & 0xffff;
}

// EV/IV en resumen: BoxStatusPanel.GetJudgeTextCode devuelve etiquetas
// SS_box_590..613 (IV exacto con color) o SS_box_577 (hiperentrenado).
__attribute__((section(".text.inc_judge")))
void *mnu_inc_judge(void *self, void *core, i32 powerId) {
    (void)self;
    if (!core) return 0;
    i32 code = 0x241;
    if (!core_is_training(core, powerId, 0)) {
        code = 0x24e + core_get_talent(core, powerId, 0);
    }
    char tmp[16];
    const char *pre = "SS_box_";
    for (i32 i = 0; i < 7; i++) tmp[i] = pre[i];
    i32 n = 0;
    if (code >= 100) { tmp[7 + n++] = (char)('0' + (code / 100) % 10); }
    if (code >= 10) { tmp[7 + n++] = (char)('0' + (code / 10) % 10); }
    tmp[7 + n++] = (char)('0' + code % 10);
    return inc_str(tmp, 7 + n);
}

__attribute__((section(".text.inc_boxstr")))
void *inc_mk_box(i32 code) {
    char tmp[16];
    const char *pre = "SS_box_";
    for (i32 i = 0; i < 7; i++) tmp[i] = pre[i];
    i32 n = 0;
    if (code >= 100) tmp[7 + n++] = (char)('0' + (code / 100) % 10);
    if (code >= 10) tmp[7 + n++] = (char)('0' + (code / 10) % 10);
    tmp[7 + n++] = (char)('0' + code % 10);
    return inc_str(tmp, 7 + n);
}

__attribute__((section(".text.inc_psa_stat")))
static void mnu_inc_psa_stat(void *self, void *pk, i32 ci, i32 mode) {
    void *items = *(void **)((char *)self + 0x70);
    void *pmap = *(void **)((char *)self + 0xc8);
    if (!items || !pmap || !pk) return;
    i32 n = *(i32 *)((char *)items + 0x18);
    i32 pn = *(i32 *)((char *)pmap + 0x18);
    if (ci < 0 || ci >= n || ci >= pn) return;
    void *item = *(void **)((char *)items + 0x20 + ci * 8);
    if (!item) return;
    void *text = *(void **)((char *)item + 0x18);
    if (!text) return;
    i32 powerId = *(i32 *)((char *)pmap + 0x20 + ci * 4);
    void *file = inc_str("ss_box", 6);
    void *label = 0;
    if (mode == 0) {
        if (powerId == 0) {
            digit_word(0, core_get_hp(pk, 0));
            digit_word(1, core_get_maxhp(pk, 0));
            label = inc_str("SS_box_018", 10);
        } else {
            digit_word(0, core_get_power(pk, powerId, 0));
            label = inc_str("SS_box_026", 10);
        }
    } else if (mode == 1) {
        i32 talent = core_get_talent(pk, powerId, 0);
        digit_word(0, talent);
        if (core_is_training(pk, powerId, 0)) label = inc_str("SS_box_577", 10);
        else label = inc_mk_box(0x24e + talent);
    } else {
        digit_word(0, core_get_effort(pk, powerId, 0));
        label = inc_str("SS_box_026", 10);
    }
    if (label) ui_text_setup(text, file, label, 0);
}

__attribute__((section(".text.inc_psa_sel")))
void mnu_inc_psa_select(void *self, i32 idx, i32 isInit) {
    if (!self) return;
    i32 cur = *(i32 *)((char *)self + 0xb8);
    if (cur == idx && !isInit) return;
    *(i32 *)((char *)self + 0xb8) = idx;
    void *root = *(void **)((char *)self + 0x90);
    if (root) {
        i32 cc = transform_childcount(root, 0);
        for (i32 i = 0; i < cc; i++) {
            void *child = transform_getchild(root, i, 0);
            if (!child) continue;
            void *go = comp_get_gameobject(child, 0);
            if (!go) continue;
            i32 want = (idx == 0) ? (i == 0) : (i == 1);
            go_setactive(go, want, 0);
        }
    }
    void *items = *(void **)((char *)self + 0x70);
    if (!items) return;
    i32 n = *(i32 *)((char *)items + 0x18);
    void *pk = *(void **)((char *)self + 0x18);
    for (i32 i = 0; i < n; i++) {
        void *item = *(void **)((char *)items + 0x20 + i * 8);
        if (!item) continue;
        void *text = *(void **)((char *)item + 0x18);
        if (!text) continue;
        void *go = comp_get_gameobject(text, 0);
        if (go) go_setactive(go, 1, 0);
        mnu_inc_psa_stat(self, pk, i, idx);
    }
}

__attribute__((section(".text.inc_psa_upd")))
i32 mnu_inc_psa_update(void *self, float dt) {
    (void)dt;
    if (!self) return 0;
    void *go = comp_get_gameobject(self, 0);
    if (!go || !go_get_active(go, 0)) return 0;
    void *input = *(void **)((char *)self + 0x28);
    if (!input) return 0;
    void *klass = inc_cell(0x2f3aa40);
    if (!klass) return 0;
    void *stat = *(void **)((char *)klass + 0xb8);
    if (!stat) return 0;
    i32 btn = *(i32 *)((char *)stat + 0x18);
    if (!input_is_push(input, btn, 0, 0)) return 0;
    i32 idx = (*(i32 *)((char *)self + 0xb8) + 1) % 3;
    mnu_inc_psa_select(self, idx, 0);
    return 1;
}

__attribute__((section(".text.inc_psa_setup")))
void mnu_inc_psa_setup(void *self, void *pk) {
    ((void (*)(void *, void *))tramp_psa_setup)(self, pk);
    if (!self) return;
    mnu_inc_psa_select(self, *(i32 *)((char *)self + 0xb8), 1);
}

// Hidden Power UI: recuerda el Pokemon del resumen/gestor de movimientos y
// muestra su tipo real en las etiquetas de tipo de movimiento.
static void *g_hp_pk;

__attribute__((section(".text.inc_psw")))
void mnu_inc_psw_setup(void *self, void *pk, i32 idx, void *mi) {
    if (pk) g_hp_pk = pk;
    ((void (*)(void *, void *, i32, void *))tramp_psw_setup)(self, pk, idx, mi);
}

__attribute__((section(".text.inc_wm")))
void mnu_inc_wm_setup(void *self, void *pk, i32 flag, void *mi) {
    if (pk) g_hp_pk = pk;
    ((void (*)(void *, void *, i32, void *))tramp_wm_setup)(self, pk, flag, mi);
}

__attribute__((section(".text.inc_box")))
void mnu_inc_box_setup(void *self, i32 flag, void *pk, void *mi) {
    if (pk) g_hp_pk = pk;
    ((void (*)(void *, i32, void *, void *))tramp_box_setup)(self, flag, pk, mi);
}

__attribute__((section(".text.inc_gettype")))
i32 mnu_inc_gettype_ui(i32 id, void *mi) {
    if (id == 237 && g_hp_pk) return core_get_mezapa(g_hp_pk, 0);
    return waza_gettype(id, mi);
}

// Regalo: anadir TM10 (Hidden Power, item 337) a la mochila si no se tiene.
__attribute__((section(".text.inc5_bagreload")))
void mnu_inc_bagreload(void *panel, i32 a, i32 b, void *mi) {
    if ((u32)pw_getitem(337) == 0) {
        i32 r = itemwork_additem(337, 1);
        __android_log_print(4, "BDPHook", "gift TM10 res=%d", r);
    }
    if ((u32)pw_getitem(428) == 0) {
        i32 r2 = itemwork_additem(428, 1);
        __android_log_print(4, "BDPHook", "gift ExplorerKit res=%d", r2);
    }
    ((void (*)(void *, i32, i32, void *))tramp_bagreload)(panel, a, b, mi);
}

// Pickup changes (Luminescent): selecciona el objeto de MonohiroiTable usando
// como columna el indice de level cap correspondiente al nivel (16,19,...,100).
__attribute__((section(".text.inc5_pickup")))
i32 mnu_inc_pickup(i32 level) {
    if (level > 100) return 0;
    static const i32 caps[14] = {16,19,26,33,39,44,49,53,56,60,62,78,85,100};
    i32 idx = 0;
    while (idx < 13 && level > caps[idx]) idx++;
    void *klass = inc_cell(0x2faf390);
    if (!klass) return 0;
    void *stat = *(void **)((char *)klass + 0xb8);
    if (!stat) return 0;
    void *table = *(void **)((char *)stat + 0x68);
    if (!table) return 0;
    void *arr = *(void **)((char *)table + 0x18);
    if (!arr) return 0;
    i32 n = *(i32 *)((char *)arr + 0x18);
    if (n <= 0) return 0;
    void *first = *(void **)((char *)arr + 0x20);
    if (!first) return 0;
    void *r0 = *(void **)((char *)first + 0x18);
    if (!r0) return 0;
    i32 maxlen = *(i32 *)((char *)r0 + 0x18);
    if (maxlen <= 0) return 0;
    if (idx >= maxlen) idx = maxlen - 1;
    i32 total = 0;
    for (i32 i = 0; i < n; i++) {
        void *sh = *(void **)((char *)arr + 0x20 + i * 8);
        if (!sh) continue;
        void *rat = *(void **)((char *)sh + 0x18);
        if (!rat) continue;
        i32 l = *(i32 *)((char *)rat + 0x18);
        if (idx < l) total += *(unsigned char *)((char *)rat + 0x20 + idx);
    }
    if (total <= 0) return 0;
    i32 roll = random_range(1, total + 1);
    i32 acc = 0;
    for (i32 i = 0; i < n; i++) {
        void *sh = *(void **)((char *)arr + 0x20 + i * 8);
        if (!sh) continue;
        void *rat = *(void **)((char *)sh + 0x18);
        if (!rat) continue;
        i32 l = *(i32 *)((char *)rat + 0x18);
        if (idx >= l) continue;
        acc += *(unsigned char *)((char *)rat + 0x20 + idx);
        if (roll <= acc) return *(unsigned short *)((char *)sh + 0x10);
    }
    return 0;
}

// Battle Revolver (Luminescent): al moverse por el menu de accion en combate
// rota el orden visual de los botones.
__attribute__((section(".text.inc5_prepara")))
void mnu_inc_prepara(void *self, i32 forward) {
    ((void (*)(void *, i32))tramp_prepara)(self, forward);
    if (!self) return;
    void *tr = comp_get_transform(self, 0);
    if (!tr) return;
    void *c0 = transform_getchild(tr, 0, 0);
    if (!c0) return;
    void *top = transform_getchild(c0, 0, 0);
    void *bottom = transform_getchild(c0, 3, 0);
    if (forward) { if (top) transform_setsibling(top, 3, 0); }
    else { if (bottom) transform_setsibling(bottom, 0, 0); }
}

// Trainer Double Battle: si FLAG_TRAINER_DOUBLE (2196) esta activo, fuerza
// regla de combate doble en SetupBattleTrainer.
__attribute__((section(".text.inc5_setuptrainer")))
void mnu_inc_setuptrainer(void *param, i32 arena, i32 attr, i32 weather, i32 rule,
                          i32 e0, i32 e1, i32 partner) {
    if (pw_getbool(2196)) rule = 1;
    ((void (*)(void *, i32, i32, i32, i32, i32, i32, i32))tramp_setuptrainer)(
        param, arena, attr, weather, rule, e0, e1, partner);
}

// Visible Shiny Eggs: huevo normal 20 / Manaphy 120; si es shiny 21 / 121.
__attribute__((section(".text.inc5_uniqueid")))
i32 mnu_inc_uniqueid(i32 mons, i32 form, i32 sex, i32 rareType, i32 isEgg) {
    i32 rare = (rareType & 0xff) != 0;
    if (isEgg) {
        if (mons == 490) return rare ? 121 : 120;
        return rare ? 21 : 20;
    }
    i32 id = mons * 10000 + form * 100 + (sex & 0xff) * 10;
    return id | rare;
}

// Formas en el Subterraneo: decodifica monsNo empaquetado (species | form<<16).
__attribute__((section(".text.inc5_ugcreate")))
void *mnu_inc_ug_create(void *self, i32 monsNo, i32 b) {
    if (monsNo >> 16) __android_log_print(4, "BDPHook", "ug mons=%x", monsNo);
    return ((void *(*)(void *, i32, i32))tramp_ugcreate)(self, monsNo, b);
}

__asm__(
    ".section .text.inc5_ugstub,\"ax\"\n"
    ".global mnu_inc_ugstub\n"
    "mnu_inc_ugstub:\n"
    "  and w8, w21, #0xffff\n"
    "  str w8, [x20, #0x38]\n"
    "  lsr w8, w21, #16\n"
    "  strh w8, [x20, #0x3c]\n"
    "  adrp x16, ug_target\n"
    "  add x16, x16, #:lo12:ug_target\n"
    "  br x16\n"
);

__attribute__((section(".text.inc5_ugpokedata")))
void *mnu_inc_ug_pokedata(i32 monsNo) {
    return ((void *(*)(i32))tramp_ugpokedata)(monsNo & 0xffff);
}

// More Time Flags: limpia tambien los flags diarios TMFLG_LUMI_000..019 (4100..4119).
__attribute__((section(".text.inc5_resetscript")))
void mnu_inc_resetscript(void) {
    ((void (*)(void))tramp_resetscript)();
    for (i32 f = 4100; f <= 4119; f++) flag_set(f, 0, 0);
}

// Battle Escape Flag: FLAG_CANT_ESCAPE (2591) impide huir en combate.
__attribute__((section(".text.inc5_esc1")))
i32 mnu_inc_isescape(void *self) {
    if (pw_getbool(2591) || !self) return 0;
    if (*(i32 *)((char *)self + 0x70) == 2) return 0;
    void *setup = *(void **)((char *)self + 0x10);
    if (!setup) return 0;
    i32 comp = *(i32 *)((char *)setup + 0x10);
    if (comp == 0) return 1;
    return (comp & ~1) == 2;
}

__attribute__((section(".text.inc5_esc2")))
i32 mnu_inc_escapemode(void *self) {
    if (pw_getbool(2591) || !self) return 1;
    if (*(i32 *)((char *)self + 0x70) == 2) return 1;
    void *setup = *(void **)((char *)self + 0x10);
    if (!setup) return 1;
    i32 comp = *(i32 *)((char *)setup + 0x10);
    static const i32 tbl[4] = {0, 1, 2, 2};
    if (comp < 0 || comp > 3) return 1;
    return tbl[comp];
}

__attribute__((section(".text.inc5_esc3")))
i32 mnu_inc_canuseesc(void *self) {
    if (pw_getbool(2591) || !self) return 0;
    if (*(i32 *)((char *)self + 0x70) == 2) return 0;
    void *setup = *(void **)((char *)self + 0x10);
    if (!setup) return 0;
    return *(i32 *)((char *)setup + 0x10) == 0;
}

__attribute__((section(".text.inc5_esc4")))
i32 mnu_inc_section_canuseesc(void *self) {
    if (pw_getbool(2591) || !self) return 0;
    if (section_getrule(self, 0) == 2) return 0;
    return section_getcompetitor(self, 0) == 0;
}

__attribute__((section(".text.inc5_esc5")))
i32 mnu_inc_escape(void *self, void *poke) {
    i32 r = ((i32 (*)(void *, void *))tramp_escape)(self, poke);
    if (pw_getbool(2591)) return 0;
    return r;
}

// Wild Held Item Rates: replica Luminescent de EncountTools.SetWildPokemonItem.
__attribute__((section(".text.inc5_wildheld")))
i32 mnu_inc_wildheld(void *pp, i32 itemRnd, i32 rnd1, i32 rnd2) {
    (void)rnd1; (void)rnd2;
    if (!pp || itemRnd < 0) return 0;
    i32 monsno = core_get_monsno(pp, 0);
    if ((core_get_item(pp, 0) & 0xffff) != 0) return 0;
    i32 formno = core_get_formno(pp, 0);
    void *personal = personal_getdata(monsno, formno, 0);
    if (!personal) return 0;
    void *party = pw_getparty();
    if (!party) return 0;
    void *first = party_getmember(party, 0);
    i32 firstRate = 0, secondRate = 0;
    if (first && !core_isegg(first, 2)) {
        i32 ab = core_gettokusei(first, 0);
        if (ab == 119 || ab == 14 || ab == 105) { firstRate = 60; secondRate = 20; }
    } else {
        firstRate = 50; secondRate = 5;
    }
    i32 item;
    if (itemRnd < firstRate) item = *(unsigned short *)((char *)personal + 0x28);
    else if (itemRnd < secondRate + firstRate) item = *(unsigned short *)((char *)personal + 0x2a);
    else item = *(unsigned short *)((char *)personal + 0x2c);
    core_setitem(pp, item, 0);
    return item;
}

// NPC Collision Audio: pide el SE de golpe si el jugador se mueve contra un NPC.
__attribute__((section(".text.inc5_bonk")))
i32 mnu_inc_bonk(void *self, float vx, float vy, float vz, void *after, void *normal) {
    i32 r = ((i32 (*)(void *, float, float, float, void *, void *))tramp_bonk)(
        self, vx, vy, vz, after, normal);
    if (!self) return r;
    void *klass = inc_cell(0x2f3c9b0);
    if (!klass) return r;
    void *sf = *(void **)((char *)klass + 0xb8);
    if (!sf) return r;
    float sx = *(float *)((char *)sf + 0x0);
    float sy = *(float *)((char *)sf + 0x4);
    float dx = *(float *)((char *)sf + 0x10);
    float dy = *(float *)((char *)sf + 0x14);
    if (sx != 0.0f || sy != 0.0f || dx != 0.0f || dy != 0.0f) {
        *(unsigned char *)((char *)self + 0x209) = 1;
    }
    return r;
}

// More Balls: los IDs 1..37 (38 bolas, incluidas las nuevas de Luminescent) no son "Strange Ball".
__attribute__((section(".text.mnu_strangeball")))
i32 mnu_inc_strangeball(i32 ballid) {
    ballid &= 0xff;
    return ballid == 0 || ballid >= 38;
}

// Surf End Check: en el Mundo Distorsion no se corta el surf al llegar al borde.
__attribute__((section(".text.inc5_surfend")))
i32 mnu_inc_surfend(void *self, float x, float y) {
    if (pw_getzone() == 661) return 0;
    return ((i32 (*)(void *, float, float))tramp_surfend)(self, x, y);
}

// Turn Counter: al finalizar batalla guarda el numero de turnos en WK_LAST_BATTLE_TURN_COUNTER (449).
__attribute__((section(".text.inc5_leaven")))
void *mnu_inc_leaven(void *mainModule) {
    if (mainModule) {
        void *bvs = mainmodule_getbvs(mainModule);
        i32 turns = bvs ? bvs_getturncount(bvs) : 0;
        evc_playerwork_setint(449, turns);
        __android_log_print(4, "BDPHook", "battle turns=%d", turns);
    }
    return leaven_coro(mainModule, 0);
}

// Contest NPC Forms: la tabla del mod empaqueta monsNo|form<<16 en npcLevel y
// npcLevel|shiny<<3 en monsNo. El predicado debe comparar el nivel desempaquetado.
__attribute__((section(".text.inc5_contest")))
i32 mnu_inc_contest_pred(void *dc, void *lvlData) {
    if (!dc || !lvlData) return 0;
    void *npcData = *(void **)((char *)dc + 0x10);
    if (!npcData) return 0;
    i32 npcLevel = (i32)(*(unsigned short *)((char *)npcData + 0x14) & 7);
    return *(i32 *)((char *)lvlData + 0x14) == npcLevel;
}

__attribute__((section(".text.inc5_contest")))
void mnu_inc_setcommonparam(void *self, void *npc, void *entry) {
    if (self && entry) {
        void *md = *(void **)((char *)self + 0x90);
        if (md) {
            void *arr = *(void **)((char *)md + 0x60);
            i32 idx = *(i32 *)((char *)entry + 0x70);
            if (arr) {
                i32 len = *(i32 *)((char *)arr + 0x18);
                if (idx >= 0 && idx < len) {
                    void *npcData = *(void **)((char *)arr + 0x20 + (long)idx * 8);
                    if (npcData) {
                        u32 packed = *(u32 *)((char *)npcData + 0x2c);
                        *(u32 *)((char *)entry + 0x64) = packed >> 16;
                        unsigned short mons = *(unsigned short *)((char *)npcData + 0x14);
                        unsigned char shiny = (mons & 8) ? 1 : 0;
                        *(unsigned char *)((char *)entry + 0x7e) = shiny;
                        *(unsigned char *)((char *)entry + 0x52) = shiny;
                    }
                }
            }
        }
    }
    setcommonparam(self, npc, entry);
}

// ===== Battle handlers (Luminescent) =====
// Habilidades que el motor de BDSP ya tiene: se ajustan a los valores de Luminescent.
__attribute__((section(".text.mnu_battle")))
void mnu_inc_ironfist(void **args, unsigned char pokeID) {
    if (common_geteventvar(args, 3, 0) != (i32)pokeID) return;
    i32 waza = common_geteventvar(args, 18, 0);
    if (waza_getflag(waza, 7, 0))
        common_muleventvar(args, 52, 6144, 0);
}

__attribute__((section(".text.mnu_battle")))
void mnu_inc_galewings(void **args, unsigned char pokeID) {
    if (common_geteventvar(args, 3, 0) != (i32)pokeID) return;
    if (common_geteventvar(args, 22, 0) != 2) return;
    i32 prio = common_geteventvar(args, 25, 0);
    common_rewriteeventvar(args, 25, prio + 1, 0);
}

__attribute__((section(".text.mnu_battle")))
void mnu_inc_megalauncher(void **args, unsigned char pokeID) {
    if (common_geteventvar(args, 3, 0) != (i32)pokeID) return;
    i32 waza = common_geteventvar(args, 18, 0);
    switch (waza) {
        case 352: case 396: case 399: case 406:
        case 430: case 618: case 805: case 890:
            common_muleventvar(args, 52, 6144, 0);
            break;
        default: break;
    }
}

__attribute__((section(".text.mnu_battle")))
i32 mnu_inc_runaway(void *self, void *procPoke, void *pokeID, void *tokuseiID) {
    if (procPoke) {
        i32 tok = btl_getvalue(procPoke, 0x12, 0) & 0xffff;
        if (tok == 50) return 5; // CANTESC_NULL
    }
    return ((i32 (*)(void *, void *, void *, void *))tramp_runaway)(self, procPoke, pokeID, tokuseiID);
}

// Sharpness: handler nuevo registrado en Handler.Tokusei (tabla ampliada de 241 a 242).
static unsigned char g_mi_add[0x60];
static unsigned char g_mi_handler[0x60];
static i32 g_mi_ok;
static void *g_sharp_table;

static void *mnu_add_sharpness(void);
static void mnu_sharpness_power(void **args, unsigned char pokeID);

__attribute__((section(".text.inc5_battle")))
static void inc_init_mi(void) {
    if (g_mi_ok) return;
    void *klass = inc_cell(0x2f5e0c8);
    const void *m_add = klass ? il2cpp_class_get_method_from_name(klass, "ADD_HayateNoTsubasa", 1) : 0;
    const void *m_h = klass ? il2cpp_class_get_method_from_name(klass, "handler_TetunoKobusi", 2) : 0;
    if (!m_add || !m_h) {
        __android_log_print(4, "BDPHook", "battle mi missing %p %p", m_add, m_h);
        return;
    }
    for (i32 i = 0; i < 0x60; i++) {
        g_mi_add[i] = ((const unsigned char *)m_add)[i];
        g_mi_handler[i] = ((const unsigned char *)m_h)[i];
    }
    *(void **)g_mi_add = (void *)&mnu_add_sharpness;
    *(void **)g_mi_handler = (void *)&mnu_sharpness_power;
    g_mi_ok = 1;
}

__attribute__((section(".text.inc5_battle")))
void *mnu_inc_tokusei_newarray(void *klass, i32 size) {
    void *arr = codegen_array_new(klass, size);
    if (!arr) return arr;
    inc_init_mi();
    if (g_mi_ok) {
        void *hgf_klass = inc_cell(0x2fc92a8);
        if (hgf_klass) {
            void *del = codegen_new(hgf_klass);
            if (del) {
                handlergetfunc_ctor(del, 0, g_mi_add);
                __android_log_print(4, "BDPHook", "tokusei table hooked size=%d", size);
                char *slot = (char *)arr + 0x20 + 241 * 16;
                *(i32 *)slot = 292; // Sharpness
                *(void **)(slot + 8) = del;
            }
        }
    }
    mnu_inc_extra_abilities(arr);
    return arr;
}

__attribute__((section(".text.inc5_battle")))
static void mnu_sharpness_power(void **args, unsigned char pokeID) {
    if (common_geteventvar(args, 3, 0) != (i32)pokeID) return;
    i32 waza = common_geteventvar(args, 18, 0);
    switch (waza) {
        case 15: case 75: case 163: case 210: case 232: case 306:
        case 314: case 332: case 337: case 348: case 400: case 403:
        case 404: case 421: case 427: case 440: case 533: case 534:
        case 548: case 669: case 684: case 781: case 830: case 845:
        case 860: case 869: case 875: case 891: case 895: case 910:
        case 911:
            common_muleventvar(args, 52, 6144, 0);
            break;
        default: break;
    }
}

__attribute__((section(".text.inc5_battle")))
static void *mnu_add_sharpness(void) {
    if (g_sharp_table) return g_sharp_table;
    inc_init_mi();
    if (!g_mi_ok) return 0;
    void *ev_klass = inc_cell(0x2f2abb8);
    void *tbl_klass = inc_cell(0x2f86ae8);
    void *arr_klass = inc_cell(0x2f31818);
    if (!ev_klass || !tbl_klass || !arr_klass) {
        __android_log_print(4, "BDPHook", "sharp classes missing %p %p %p", ev_klass, tbl_klass, arr_klass);
        return 0;
    }
    void *ev = codegen_new(ev_klass);
    eventhandler_ctor(ev, 0, g_mi_handler);
    void *arr = codegen_array_new(arr_klass, 1);
    void *tbl = codegen_new(tbl_klass);
    eventhandlertable_ctor(tbl, 70, ev); // EventID.WAZA_POWER
    if (arr && tbl) {
        *(void **)((char *)arr + 0x20) = tbl;
        g_sharp_table = arr;
        __android_log_print(4, "BDPHook", "sharpness table ready");
    }
    return arr;
}


// Static Held Items: los combates salvajes de evento tambien asignan objeto equipado.
__attribute__((section(".cave7")))
void *mnu_inc_eventwild_item(void *party, i32 idx, void *mi) {
    (void)mi;
    void *p0 = party_getmember(party, 0);
    if (p0) {
        i32 roll = random_range(0, 100);
        mnu_inc_wildheld(p0, roll, 0, 0);
    }
    return party_getmember(party, idx);
}

// Swarm Forms: ruta de assets y nombre para monsNo empaquetado con forma en bits altos.
__attribute__((section(".cave7")))
void *mnu_inc_swarm_path(void *monsLv, void *fmt, void *arg, void *mi) {
    (void)mi;
    if (monsLv) {
        i32 full = *(i32 *)((char *)monsLv + 0x28);
        i32 monsno = full & 0xffff;
        i32 formno = (full >> 16) & 0xffff;
        void *personal = personal_getdata(monsno, formno, 0);
        i32 sex = 0;
        if (personal) {
            u8 sr = *(u8 *)((char *)personal + 0x2e);
            if (sr == 254) sex = 1;
            else if (sr == 255) sex = 2;
        }
        void *catalog = data_get_catalog(monsno, formno, sex, 0, 0, 0);
        if (catalog) {
            void *asset = *(void **)((char *)catalog + 0x28);
            if (asset) {
                void *prefix = inc_str("pokemons/field/", 15);
                void *path = string_concat(prefix, asset, 0);
                if (path) return path;
            }
        }
    }
    return string_format(fmt, arg, 0);
}

__attribute__((section(".cave7"), naked))
void mnu_inc_swarm_load(void) {
    __asm__ volatile(
        "mov x2, x1\n"
        "mov x1, x0\n"
        "mov x0, x20\n"
        "mov x3, xzr\n"
        "b mnu_inc_swarm_path\n");
}

__attribute__((section(".cave7")))
void *mnu_inc_mons_word(void *mgr, void *fileName, i32 label, void *mi) {
    return get_name_model(mgr, fileName, label & 0xffff, mi);
}

__attribute__((section(".cave7")))
i32 mnu_inc_swarmzone(void) {
    ((i32 (*)(void))tramp_swarmzone)();
    return 385;
}

// Fake StopData: entidades STOPDATA_<label> disparan scripts al entrar.
__attribute__((section(".cave7")))
static i32 inc_is_stopdata(void *str) {
    if (!str) return 0;
    i32 len = *(i32 *)((char *)str + 0x10);
    if (len < 9) return 0;
    const char *p = "STOPDATA_";
    unsigned short *c = (unsigned short *)((char *)str + 0x14);
    for (i32 i = 0; i < 9; i++)
        if (c[i] != (unsigned short)(unsigned char)p[i]) return 0;
    return 1;
}

__attribute__((section(".cave7")))
void mnu_inc_fe_awake(void *self, void *mi) {
    ((void (*)(void *, void *))tramp_fe_awake)(self, mi);
    if (!self) return;
    void *name = *(void **)((char *)self + 0x18);
    if (inc_is_stopdata(name)) *(u8 *)((char *)self + 0x108) = 1;
}

__attribute__((section(".cave7")))
void mnu_inc_onevententer(void *self, float dt, void *evt, void *mi) {
    ((void (*)(void *, float, void *, void *))tramp_onevententer)(self, dt, evt, mi);
    if (!self || !evt) return;
    void *player = em_get_active_player(0);
    if (!player) return;
    if (*(i32 *)((char *)player + 0x5c) != 4096) return;
    if (*(void **)((char *)self + 0xf0)) return;
    if (*(void **)((char *)self + 0x100)) return;
    if (*(void **)((char *)self + 0x108)) return;
    if (*(void **)((char *)self + 0x110)) return;
    if (*(void **)((char *)self + 0x118)) return;
    if (*(void **)((char *)self + 0xc8)) return;
    void *name = *(void **)((char *)evt + 0x18);
    if (!inc_is_stopdata(name)) return;
    i32 loc = *(i32 *)((char *)evt + 0xf0);
    i32 clip = *(i32 *)((char *)evt + 0xf8);
    if (!(loc == 500 || evc_playerwork_getint(loc) == clip)) return;
    i32 len = *(i32 *)((char *)name + 0x10);
    if (len <= 9) return;
    void *script = str_alloc(len - 9, 0);
    if (!script) return;
    unsigned short *src = (unsigned short *)((char *)name + 0x14) + 9;
    unsigned short *dst = (unsigned short *)((char *)script + 0x14);
    for (i32 i = 0; i < len - 9; i++) dst[i] = src[i];
    stop_cross_input(player, 0);
    evdm_jumplabel(self, script, 0, 0);
    __android_log_print(4, "BDPHook", "fake stopdata script triggered");
}
