// Menu contextual del equipo al estilo Luminescent: opciones "Ensenar movimientos"
// (ID 112) y "Cambiar nombre" (ID 113). Engancha PokemonWindow.OpenContextMenu
// (anade los Param antes de Cancel) y la lambda que procesa la seleccion.

typedef int i32;
typedef unsigned int u32;
typedef unsigned long long u64;

extern int __android_log_print(int prio, const char *tag, const char *fmt, ...);
extern char mnu_cave_start[];
extern char tramp_ctxsel[] __asm__("tramp_ctxsel");
extern char tramp_namedone[] __asm__("tramp_namedone");

// API IL2CPP exportada por libil2cpp.so
extern void *il2cpp_object_new(void *klass);
extern void *il2cpp_class_get_method_from_name(void *klass, const char *name, int argc);

// Metodos del juego
extern void q_list_add_param(void *list, void *item, void *mi);
extern void q_param_ctor(void *obj);
extern void *evc_collect_remind(void *pk);
extern void *evc_evdm_inst(void);
extern void *evc_playerwork_getparty(void);
extern i32 evc_partymember_getindex(void *party, void *param);
extern i32 evc_add_waza_empty(void *pk, i32 waza);
extern void evc_learn_waza(void *mgr, void *param, i32 learn, i32 unlearn);
extern i32 evc_name_in_poke(void *mgr);
extern void action_ctor(void *act, void *target, void *mi);
extern void *uim_get_instance(void *x0);
extern void *uim_create_waza(void *uim, i32 windowId, void *x2);
extern void uiwaza_open(void *win, void *param);
extern void q_metadata_init(u32 idx);
extern void evc_tmp_set_text(void *textComp, void *str);

#define LINKED_CAVE_START 0x1561d14UL

static u64 mnu_base(void) {
    u64 addr;
    __asm__ volatile(
        "adrp %0, mnu_cave_start\n"
        "add %0, %0, #:lo12:mnu_cave_start\n"
        : "=r"(addr));
    return addr - LINKED_CAVE_START;
}

static void *evc_prefs_get(void *x0);
static void *mnu_load_slot(u64 vaddr);

static i32 mnu_work_index(void) {
    void *info = mnu_load_slot(0x2f46e70);
    if (!info) return 0;
    void *inst = evc_prefs_get(info);
    if (!inst) return 0;
    void *arr = *(void **)((char *)inst + 0x20);
    if (!arr) return 0;
    i32 len = *(i32 *)((char *)arr + 0x18);
    return len > 1 ? len - 1 : 0;
}

static void *mnu_load_slot(u64 vaddr) {
    void **cell = *(void ***)(mnu_base() + vaddr);
    return cell ? *cell : 0;
}

struct mnu_arg { i32 type; i32 data; };

struct mnu_fakearr {
    void *klass;
    void *monitor;
    void *bounds;
    i32 maxlen;
    i32 pad;
    struct mnu_arg a[4];
};

struct mnu_waza_param {
    i32 bootType;
    unsigned char isFromFieldScript;
    unsigned char pad0[3];
    void *pokemonParam;
    i32 learnWazaNo;
    i32 pad1;
    void *resultCallback;
};

static u64 g_mi_remember[10];
static u64 g_mi_learn[10];
static int g_mi_ready;
static void *g_waza_pk;
static void *g_waza_evdm;
static void *g_party_item;

static void mnu_init_meta(void) {
    void *p = *(void **)(mnu_base() + 0x2f75e60);
    if (p) q_metadata_init(*(u32 *)p);
}

void mnu_waza_remember_cb(void *target, i32 learn, i32 unlearn, void *mi);
void mnu_waza_learn_cb(void *target, i32 learn, i32 unlearn, void *mi);

static int mnu_f2i(float f) {
    union { float f; i32 i; } u;
    u.f = f;
    return u.i;
}

static void *mnu_make_param(void *existing, i32 menuId) {
    void *klass = existing ? *(void **)existing : 0;
    if (!klass) return 0;
    void *obj = il2cpp_object_new(klass);
    if (!obj) return 0;
    q_param_ctor(obj);
    *(i32 *)((char *)obj + 0x10) = menuId;
    return obj;
}

__attribute__((section(".cave3"))) void mnu_add_entries(void *list, void *lastParam, void *mi, void *disp) {
    if (!list || !lastParam || !disp) return;
    void *pk = *(void **)((char *)disp + 0x28);
    if (pk) {
        void *hs = evc_collect_remind(pk);
        i32 count = hs ? *(i32 *)((char *)hs + 0x20) : 0;
        __android_log_print(4, "BDPHook", "menu: remindable=%d", count);
        if (count > 0) {
            void *p = mnu_make_param(lastParam, 112);
            if (p) q_list_add_param(list, p, mi);
        }
    }
    void *p2 = mnu_make_param(lastParam, 113);
    if (p2) q_list_add_param(list, p2, mi);
    q_list_add_param(list, lastParam, mi);
}

// Stub: conserva el LR original (0x118e590) y pasa dispClass (x19) como 4o argumento.
__asm__(
    ".section .text.mnu_stub,\"ax\"\n"
    ".global mnu_add_stub\n"
    "mnu_add_stub:\n"
    "  mov x3, x19\n"
    "  b mnu_add_entries\n"
);

static void mnu_prepare_mi(void *evdm) {
    if (g_mi_ready) return;
    void *klass = *(void **)evdm;
    void *tmpl = il2cpp_class_get_method_from_name(klass, "<EvCmdCallWazaOmoidashiUi>b__1552_0", 2);
    if (!tmpl) {
        __android_log_print(4, "BDPHook", "menu: template MethodInfo not found");
        return;
    }
    for (int i = 0; i < 10; i++) {
        g_mi_remember[i] = ((u64 *)tmpl)[i];
        g_mi_learn[i] = ((u64 *)tmpl)[i];
    }
    u64 cb_rem, cb_lrn;
    __asm__ volatile(
        "adrp %0, mnu_waza_remember_cb\n"
        "add %0, %0, #:lo12:mnu_waza_remember_cb\n"
        : "=r"(cb_rem));
    __asm__ volatile(
        "adrp %0, mnu_waza_learn_cb\n"
        "add %0, %0, #:lo12:mnu_waza_learn_cb\n"
        : "=r"(cb_lrn));
    g_mi_remember[0] = cb_rem;
    g_mi_learn[0] = cb_lrn;
    g_mi_ready = 1;
}

static void *mnu_create_action(void *evdm, u64 *fakeMi) {
    void *klass = mnu_load_slot(0x2fd8a40);
    if (!klass) {
        __android_log_print(4, "BDPHook", "menu: Action class not found");
        return 0;
    }
    void *act = il2cpp_object_new(klass);
    if (!act) return 0;
    action_ctor(act, evdm, fakeMi);
    return act;
}

static void mnu_open_waza(i32 bootType, void *pk, i32 learn, void *evdm, u64 *fakeMi) {
    mnu_init_meta();
    void *act = mnu_create_action(evdm, fakeMi);
    if (!act) return;
    void *x0 = mnu_load_slot(0x2f94bb8);
    if (!x0) {
        __android_log_print(4, "BDPHook", "menu: get_Instance info null");
        return;
    }
    void *uim = uim_get_instance(x0);
    if (!uim) {
        __android_log_print(4, "BDPHook", "menu: UIManager null");
        return;
    }
    void *typeInfo = mnu_load_slot(0x2fc3798);
    void *win = uim_create_waza(uim, 0x12, typeInfo);
    if (!win) {
        __android_log_print(4, "BDPHook", "menu: UIWazaManage null");
        return;
    }
    struct mnu_waza_param p;
    char *z = (char *)&p;
    for (unsigned int i = 0; i < sizeof(p); i++) z[i] = 0;
    p.bootType = bootType;
    p.isFromFieldScript = 1;
    p.pokemonParam = pk;
    p.learnWazaNo = learn;
    p.resultCallback = act;
    uiwaza_open(win, &p);
}

__attribute__((section(".cave3"))) void mnu_waza_remember_cb(void *target, i32 learn, i32 unlearn, void *mi) {
    (void)target; (void)unlearn; (void)mi;
    if (learn == 0 || !g_waza_pk || !g_waza_evdm) return;
    i32 res = evc_add_waza_empty(g_waza_pk, learn);
    __android_log_print(4, "BDPHook", "menu: remember %d res=%d", learn, res);
    if (res == 0) return;
    mnu_open_waza(2, g_waza_pk, learn, g_waza_evdm, g_mi_learn);
}

__attribute__((section(".cave3"))) void mnu_waza_learn_cb(void *target, i32 learn, i32 unlearn, void *mi) {
    (void)target; (void)mi;
    if (learn == 0 || unlearn == 0 || !g_waza_pk || !g_waza_evdm) return;
    __android_log_print(4, "BDPHook", "menu: learn %d forget %d", learn, unlearn);
    evc_learn_waza(g_waza_evdm, g_waza_pk, learn, unlearn);
}

static void mnu_open_relearner(void *disp) {
    void *pk = *(void **)((char *)disp + 0x28);
    void *evdm = evc_evdm_inst();
    if (!pk || !evdm) return;
    mnu_prepare_mi(evdm);
    if (!g_mi_ready) return;
    g_waza_pk = pk;
    g_waza_evdm = evdm;
    __android_log_print(4, "BDPHook", "menu: open relearner");
    mnu_open_waza(0, pk, 0, evdm, g_mi_remember);
}

static void mnu_open_rename(void *disp) {
    void *pk = *(void **)((char *)disp + 0x28);
    void *evdm = evc_evdm_inst();
    if (!pk || !evdm) return;
    g_party_item = *(void **)((char *)disp + 0x10);
    void *party = evc_playerwork_getparty();
    i32 index = party ? evc_partymember_getindex(party, pk) : -1;
    if (index < 0) index = 0;
    i32 resultWork = mnu_work_index();
    __android_log_print(4, "BDPHook", "menu: rename idx=%d work=%d", index, resultWork);

    static struct mnu_fakearr args;
    args.maxlen = 4;
    args.a[0].type = 0; args.a[0].data = 0;
    args.a[1].type = 1; args.a[1].data = mnu_f2i((float)index);
    args.a[2].type = 1; args.a[2].data = mnu_f2i(-1.0f);
    args.a[3].type = 2; args.a[3].data = resultWork;

    void **evargSlot = (void **)((char *)evdm + 0x480);
    void *oldArg = *evargSlot;
    i32 *state = (i32 *)((char *)evdm + 0x418);
    *state = 0;
    *evargSlot = &args;
    i32 ret = evc_name_in_poke(evdm);
    *evargSlot = oldArg;
    __android_log_print(4, "BDPHook", "menu: keyboard ret=%d state=%d", ret, *state);
}

__attribute__((section(".cave3"))) void mnu_name_done_hook(void *disp, i32 ok, void *text) {
    ((void (*)(void *, i32, void *))tramp_namedone)(disp, ok, text);
    if (ok && text && g_party_item) {
        void *nameUi = *(void **)((char *)g_party_item + 0x30);
        if (nameUi) {
            evc_tmp_set_text(nameUi, text);
            __android_log_print(4, "BDPHook", "menu: name label refreshed");
        }
        g_party_item = 0;
    }
}

__attribute__((section(".cave3"))) i32 mnu_select_hook(void *disp, void *item) {
    void *param = item ? *(void **)((char *)item + 0x28) : 0;
    i32 id = param ? *(i32 *)((char *)param + 0x10) : -1;
    if (id == 112) mnu_open_relearner(disp);
    else if (id == 113) mnu_open_rename(disp);
    else __android_log_print(4, "BDPHook", "menu: select %d", id);
    return ((i32 (*)(void *, void *))tramp_ctxsel)(disp, item);
}
