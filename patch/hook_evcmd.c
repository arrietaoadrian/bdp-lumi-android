// Implementacion nativa de los comandos ev_script exclusivos de Luminescent
// que el libil2cpp.so Android no trae (RunEvCmd los trata como no-op si son >= 1235):
//   1237 _TEMOTI_BOX_FORMNO, 1239 _RELEASE_BOX_POKE, 1240 _TOGGLE_COLLISION_BOX,
//   1241 _INSTALL_CHECK, 1248 _CHANGE_FORMNO.
// Se engancha en EvDataManager::RunEvCmd (0xeb7d74) mediante patch_final.py.

typedef int i32;
typedef unsigned int u32;
typedef unsigned short u16;

extern int __android_log_print(int prio, const char *tag, const char *fmt, ...);
extern char tramp_cmd[] __asm__("tramp_cmd");

// API IL2CPP exportada por libil2cpp.so (direcciones resueltas con --defsym)
extern void *il2cpp_domain_get(void);
extern void **il2cpp_domain_get_assemblies(void *domain, unsigned long *size);
extern void *il2cpp_assembly_get_image(void *assembly);
extern void *il2cpp_class_from_name(void *image, const char *namespaze, const char *name);
extern void *il2cpp_class_get_type(void *klass);
extern void *il2cpp_type_get_object(void *type);

// Metodos del juego (direcciones fijas de este libil2cpp.so, resueltas con --defsym)
extern void *evc_get_pokemon_param(void *self, i32 tray, i32 idx);
extern i32 evc_get_pokemon_formno(void *self, void *param);
extern i32 evc_playerwork_getint(i32 work);
extern void evc_playerwork_setint(i32 work, i32 val);
extern void *evc_playerwork_getparty(void);
extern void evc_partymember_remove(void *party, u32 idx);
extern void evc_box_clearpokemon(i32 tray, i32 pos);
extern i32 evc_coreparam_isnull(void *p);
extern i32 evc_coreparam_isegg(void *p, i32 type);
extern void evc_coreparam_changeform(void *p, u16 form, void *res);
extern void evc_zukan_setpoke(void *p, i32 get);
extern void *evc_gameobject_find(void *str);
extern void *evc_gameobject_getcomponent(void *obj, void *type);
extern void evc_collider_setenabled(void *collider, i32 en);
extern void *evc_evdata_getstring(void *evdata, i32 idx);

// EvDataManager: _evData en +0x468, _evArg en +0x480
// EvScriptData: EvData en +0x10
// Il2CppArray: max_length en +0x18, elementos en +0x20 (cada Aregment: argType +0, data +4)
#define EVARG(self) (*(void **)((char *)(self) + 0x480))
#define EVDATA(self) (*(void **)((char *)(self) + 0x468))

static void *evc_arg(void *args, int i) { return (char *)args + 0x20 + 8 * i; }
static i32 evc_argc(void *args) { return args ? *(i32 *)((char *)args + 0x18) : 0; }
static i32 evc_type(void *a) { return *(i32 *)a; }
static i32 evc_data(void *a) { return *(i32 *)((char *)a + 4); }

static i32 evc_val(void *a) {
    i32 t = evc_type(a), d = evc_data(a);
    if (t == 2) return evc_playerwork_getint(d);
    if (t == 1) {
        union { i32 i; float f; } u;
        u.i = d;
        return (i32)u.f;
    }
    return 0;
}

static void evc_set_work(void *a, i32 v) {
    if (evc_type(a) == 2) evc_playerwork_setint(evc_data(a), v);
}

static int evc_null_or_egg(void *p) {
    if (!p) return 1;
    if (evc_coreparam_isnull(p)) return 1;
    return evc_coreparam_isegg(p, 2) ? 1 : 0;
}

static void *evc_box_type(void) {
    static int tried;
    static void *type_obj;
    if (!tried) {
        void *dom, **asms, *img, *klass;
        unsigned long n = 0, i;
        tried = 1;
        dom = il2cpp_domain_get();
        if (!dom) return 0;
        asms = il2cpp_domain_get_assemblies(dom, &n);
        if (!asms) return 0;
        for (i = 0; i < n; i++) {
            img = il2cpp_assembly_get_image(asms[i]);
            if (!img) continue;
            klass = il2cpp_class_from_name(img, "UnityEngine", "BoxCollider");
            if (klass) {
                type_obj = il2cpp_type_get_object(il2cpp_class_get_type(klass));
                break;
            }
        }
    }
    return type_obj;
}

__attribute__((section(".cave3"))) static i32 evc_install_check(void *self) {
    void *args = EVARG(self);
    if (evc_argc(args) >= 2) evc_set_work(evc_arg(args, 1), 69);
    return 1;
}

__attribute__((section(".cave3"))) static i32 evc_box_formno(void *self) {
    void *args = EVARG(self);
    if (evc_argc(args) >= 4) {
        i32 index = evc_val(evc_arg(args, 1));
        i32 tray = evc_val(evc_arg(args, 2));
        void *p = evc_get_pokemon_param(self, tray, index);
        i32 res = -1;
        if (!evc_null_or_egg(p)) res = evc_get_pokemon_formno(self, p);
        evc_set_work(evc_arg(args, 3), res);
    }
    return 1;
}

__attribute__((section(".cave3"))) static i32 evc_box_release(void *self) {
    void *args = EVARG(self);
    if (evc_argc(args) >= 3) {
        i32 index = evc_val(evc_arg(args, 1));
        i32 tray = evc_val(evc_arg(args, 2));
        void *p = evc_get_pokemon_param(self, tray, index);
        if (!evc_null_or_egg(p)) {
            if (tray > -1) {
                evc_box_clearpokemon(tray, index);
            } else {
                void *party = evc_playerwork_getparty();
                if (party) evc_partymember_remove(party, (u32)index);
            }
        }
    }
    return 1;
}

__attribute__((section(".cave3"))) static i32 evc_toggle_collision(void *self) {
    void *args = EVARG(self);
    if (evc_argc(args) >= 2 && evc_type(evc_arg(args, 1)) == 5) {
        void *evsd = EVDATA(self);
        void *evdata = evsd ? *(void **)((char *)evsd + 0x10) : 0;
        if (evdata) {
            void *name = evc_evdata_getstring(evdata, evc_data(evc_arg(args, 1)));
            if (name) {
                void *obj = evc_gameobject_find(name);
                if (obj) {
                    void *type = evc_box_type();
                    if (type) {
                        void *col = evc_gameobject_getcomponent(obj, type);
                        if (col && evc_argc(args) >= 3) {
                            i32 value = evc_val(evc_arg(args, 2));
                            evc_collider_setenabled(col, value != 0);
                        }
                    }
                }
            }
        }
    }
    return 1;
}

__attribute__((section(".cave3"))) static i32 evc_change_formno(void *self) {
    void *args = EVARG(self);
    if (evc_argc(args) >= 4) {
        i32 index = evc_val(evc_arg(args, 1));
        i32 tray = evc_val(evc_arg(args, 2));
        i32 form = evc_val(evc_arg(args, 3));
        void *p = evc_get_pokemon_param(self, tray, index);
        if (!evc_null_or_egg(p)) {
            evc_coreparam_changeform(p, (u16)form, 0);
            evc_zukan_setpoke(p, 3);
        }
    }
    return 1;
}

__attribute__((section(".cave3"))) int hook_run_evcmd(void *self, i32 index) {
    switch (index) {
        case 1237: __android_log_print(4, "BDPHook", "evcmd 1237"); return evc_box_formno(self);
        case 1239: __android_log_print(4, "BDPHook", "evcmd 1239"); return evc_box_release(self);
        case 1240: __android_log_print(4, "BDPHook", "evcmd 1240"); return evc_toggle_collision(self);
        case 1241: __android_log_print(4, "BDPHook", "evcmd 1241"); return evc_install_check(self);
        case 1248: __android_log_print(4, "BDPHook", "evcmd 1248"); return evc_change_formno(self);
        default: break;
    }
    return ((int (*)(void *, i32))tramp_cmd)(self, index);
}
