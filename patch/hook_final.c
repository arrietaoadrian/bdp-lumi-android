#include <jni.h>
#include <stdint.h>

typedef long long i64;
typedef unsigned int u32;
typedef unsigned long long u64;

extern int __android_log_print(int prio, const char *tag, const char *fmt, ...);
extern void *dlopen(const char *filename, int flag);
extern void *dlsym(void *handle, const char *symbol);
extern int clock_gettime(int clk_id, void *tp);
extern char tramp_sv[] __asm__("tramp_sv");
extern char tramp_sample[] __asm__("tramp_sample");
extern char tramp_init[] __asm__("tramp_init");
extern char tramp_apply[] __asm__("tramp_apply");
extern char tramp_ui[] __asm__("tramp_ui");

#define CLOCK_MONOTONIC 1
struct ts { long tv_sec; long tv_nsec; };
struct VibVal { float ampLow, freqLow, ampHigh, freqHigh; };

static i64 now_ms(void) {
    struct ts t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (i64)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}
static void logv(int v) { __android_log_print(4, "BDPHook", "v=%d", v); }

static JavaVM *g_vm;
static JNIEnv *g_env;
static int g_tried_vm;
static jobject g_dev;
static int g_dev_id;
static jobject g_vib[2];
static int g_nvib;
static jobject g_session;
static int g_light_color;
static i64 g_last_tick, g_last_rumble, g_last_vibcall;
static int g_rumble;
static float g_last_amp;
static int g_dbg;
static jclass g_ds4_cls;
static jmethodID m_ds4_start, m_ds4_vib, m_ds4_led, m_ds4_stop;
static i64 g_ds4_try;
static jmethodID m_getdevids, m_getdev, m_getsrc, m_getvmgr, m_getvids, m_getvib;
static jmethodID m_vvib, m_vcancel, m_oneshot;
static jmethodID m_getlm, m_getlights, m_opensession, m_reqlights;
static jmethodID m_list_size, m_list_get;
static jmethodID m_lsb_ctor, m_ls_color, m_ls_build, m_lrb_ctor, m_lr_add, m_lr_build;
static i64 g_last_battle_ms, g_last_battle_vib;
static int g_battle_active, g_battle_seen;
static int g_hp_color;
static u32 g_last_p_hp, g_last_p_max, g_last_e_hp, g_last_e_max;
static int g_have_p_hp, g_have_e_hp;
static u32 g_last_p_id, g_last_e_id;
static int battle_color(void) { return g_hp_color ? g_hp_color : 0xFF2CC8FF; }

__attribute__((section(".cave2"))) static int get_env(void) {
    JNIEnv *env = 0;
    if (g_env) return 1;
    if (g_tried_vm) return 0;
    g_tried_vm = 1;
    void *h = dlopen("libart.so", 2);
    void *sym = h ? dlsym(h, "JNI_GetCreatedJavaVMs") : 0;
    if (!sym) { h = dlopen("libnativehelper.so", 2); sym = h ? dlsym(h, "JNI_GetCreatedJavaVMs") : 0; }
    if (!sym) sym = dlsym(0, "JNI_GetCreatedJavaVMs");
    if (!sym) { logv(-2); return 0; }
    {
        typedef jint (*fn_t)(JavaVM **, jint, jint *);
        JavaVM *vm = 0; jint n = 0;
        if (((fn_t)sym)(&vm, 1, &n) != 0 || !vm || n < 1) { logv(-3); return 0; }
        g_vm = vm;
        if ((*vm)->GetEnv(vm, (void **)&env, JNI_VERSION_1_6) == JNI_EDETACHED)
            if ((*vm)->AttachCurrentThread(vm, &env, 0) != 0) { g_tried_vm = 0; return 0; }
    }
    if (!env) { g_tried_vm = 0; return 0; }
    g_env = env;
    return 1;
}
static void clr(JNIEnv *env) { if ((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env); }

static int ensure_ds4(JNIEnv *env) {
    jobject app, loader, clsobj;
    jclass at, appcls, ldrcls, cls;
    jmethodID cur, getcl, loadcl;
    i64 t;
    if (g_ds4_cls) return 1;
    t = now_ms();
    if (t - g_ds4_try < 500) return 0;
    g_ds4_try = t;
    at = (*env)->FindClass(env, "android/app/ActivityThread");
    if (!at) { clr(env); return 0; }
    cur = (*env)->GetStaticMethodID(env, at, "currentApplication", "()Landroid/app/Application;");
    if (!cur) { clr(env); return 0; }
    app = (*env)->CallStaticObjectMethod(env, at, cur);
    if (!app) { clr(env); return 0; }
    appcls = (*env)->GetObjectClass(env, app);
    getcl = (*env)->GetMethodID(env, appcls, "getClassLoader", "()Ljava/lang/ClassLoader;");
    if (!getcl) { clr(env); return 0; }
    loader = (*env)->CallObjectMethod(env, app, getcl);
    if (!loader) { clr(env); return 0; }
    ldrcls = (*env)->GetObjectClass(env, loader);
    loadcl = (*env)->GetMethodID(env, ldrcls, "loadClass", "(Ljava/lang/String;)Ljava/lang/Class;");
    if (!loadcl) { clr(env); return 0; }
    clsobj = (*env)->CallObjectMethod(env, loader, loadcl, (*env)->NewStringUTF(env, "com.bpdpkg.Ds4Hid"));
    if (!clsobj) { clr(env); return 0; }
    cls = (jclass)clsobj;
    m_ds4_start = (*env)->GetStaticMethodID(env, cls, "start", "(Landroid/content/Context;)V");
    m_ds4_vib = (*env)->GetStaticMethodID(env, cls, "vibrate", "(IIII)V");
    m_ds4_led = (*env)->GetStaticMethodID(env, cls, "setLed", "(I)V");
    m_ds4_stop = (*env)->GetStaticMethodID(env, cls, "stop", "()V");
    if (!m_ds4_start || !m_ds4_vib) { clr(env); return 0; }
    g_ds4_cls = (*env)->NewGlobalRef(env, cls);
    (*env)->CallStaticVoidMethod(env, g_ds4_cls, m_ds4_start, app);
    clr(env);
    logv(201);
    return g_ds4_cls != 0;
}

static void ds4_vib(JNIEnv *env, int small, int large, int dur, int color) {
    if (!ensure_ds4(env)) return;
    (*env)->CallStaticVoidMethod(env, g_ds4_cls, m_ds4_vib, small, large, dur, color);
    clr(env);
}

static void ds4_led(JNIEnv *env, int color) {
    if (!ensure_ds4(env)) return;
    (*env)->CallStaticVoidMethod(env, g_ds4_cls, m_ds4_led, color);
    clr(env);
}

static void ds4_stop(JNIEnv *env) {
    if (!g_ds4_cls) return;
    (*env)->CallStaticVoidMethod(env, g_ds4_cls, m_ds4_stop);
    clr(env);
}

static int init_ids(JNIEnv *env) {
    if (m_getdevids) return 1;
    jclass c = (*env)->FindClass(env, "android/view/InputDevice");
    if (!c) return 0;
    m_getdevids = (*env)->GetStaticMethodID(env, c, "getDeviceIds", "()[I");
    m_getdev = (*env)->GetStaticMethodID(env, c, "getDevice", "(I)Landroid/view/InputDevice;");
    m_getsrc = (*env)->GetMethodID(env, c, "getSources", "()I");
    m_getvmgr = (*env)->GetMethodID(env, c, "getVibratorManager", "()Landroid/os/VibratorManager;");
    m_getlm = (*env)->GetMethodID(env, c, "getLightsManager", "()Landroid/hardware/lights/LightsManager;");
    c = (*env)->FindClass(env, "android/os/VibratorManager");
    if (c) {
        m_getvids = (*env)->GetMethodID(env, c, "getVibratorIds", "()[I");
        m_getvib = (*env)->GetMethodID(env, c, "getVibrator", "(I)Landroid/os/Vibrator;");
    }
    c = (*env)->FindClass(env, "android/os/Vibrator");
    if (c) {
        m_vvib = (*env)->GetMethodID(env, c, "vibrate", "(Landroid/os/VibrationEffect;)V");
        m_vcancel = (*env)->GetMethodID(env, c, "cancel", "()V");
    }
    c = (*env)->FindClass(env, "android/os/VibrationEffect");
    if (c) m_oneshot = (*env)->GetStaticMethodID(env, c, "createOneShot", "(JI)Landroid/os/VibrationEffect;");
    c = (*env)->FindClass(env, "android/hardware/lights/LightsManager");
    if (c) {
        m_getlights = (*env)->GetMethodID(env, c, "getLights", "()Ljava/util/List;");
        m_opensession = (*env)->GetMethodID(env, c, "openSession", "()Landroid/hardware/lights/LightsManager$LightsSession;");
    }
    c = (*env)->FindClass(env, "android/hardware/lights/LightsManager$LightsSession");
    if (c) m_reqlights = (*env)->GetMethodID(env, c, "requestLights", "(Landroid/hardware/lights/LightsRequest;)V");
    c = (*env)->FindClass(env, "java/util/List");
    if (c) {
        m_list_size = (*env)->GetMethodID(env, c, "size", "()I");
        m_list_get = (*env)->GetMethodID(env, c, "get", "(I)Ljava/lang/Object;");
    }
    c = (*env)->FindClass(env, "android/hardware/lights/LightState$Builder");
    if (c) {
        m_lsb_ctor = (*env)->GetMethodID(env, c, "<init>", "()V");
        m_ls_color = (*env)->GetMethodID(env, c, "setColor", "(I)Landroid/hardware/lights/LightState$Builder;");
        m_ls_build = (*env)->GetMethodID(env, c, "build", "()Landroid/hardware/lights/LightState;");
    }
    c = (*env)->FindClass(env, "android/hardware/lights/LightsRequest$Builder");
    if (c) {
        m_lrb_ctor = (*env)->GetMethodID(env, c, "<init>", "()V");
        m_lr_add = (*env)->GetMethodID(env, c, "addLight", "(Landroid/hardware/lights/Light;Landroid/hardware/lights/LightState;)Landroid/hardware/lights/LightsRequest$Builder;");
        m_lr_build = (*env)->GetMethodID(env, c, "build", "()Landroid/hardware/lights/LightsRequest;");
    }
    clr(env);
    return m_getdevids && m_getsrc && m_getvmgr && m_getlm;
}

static jobject make_req(JNIEnv *env, jobject list, int color) {
    jint ln, i;
    jobject lb;
    if (!list || !m_lrb_ctor || !m_lsb_ctor) return 0;
    lb = (*env)->NewObject(env, (*env)->FindClass(env, "android/hardware/lights/LightsRequest$Builder"), m_lrb_ctor);
    if (!lb) return 0;
    ln = (*env)->CallIntMethod(env, list, m_list_size);
    for (i = 0; i < ln; i++) {
        jobject light = (*env)->CallObjectMethod(env, list, m_list_get, i);
        jobject sb, sb2, st, r;
        if (!light) continue;
        sb = (*env)->NewObject(env, (*env)->FindClass(env, "android/hardware/lights/LightState$Builder"), m_lsb_ctor);
        sb2 = (*env)->CallObjectMethod(env, sb, m_ls_color, color);
        st = (*env)->CallObjectMethod(env, sb2, m_ls_build);
        r = (*env)->CallObjectMethod(env, lb, m_lr_add, light, st);
        if (r) (*env)->DeleteLocalRef(env, r);
        if (st) (*env)->DeleteLocalRef(env, st);
        if (sb2) (*env)->DeleteLocalRef(env, sb2);
        if (sb) (*env)->DeleteLocalRef(env, sb);
        (*env)->DeleteLocalRef(env, light);
    }
    return lb;
}

static void set_light(JNIEnv *env, int color) {
    jobject lm, list, lb, req;
    if (!g_dev || !g_session || color == g_light_color) return;
    lm = (*env)->CallObjectMethod(env, g_dev, m_getlm);
    if (!lm) { clr(env); return; }
    list = (*env)->CallObjectMethod(env, lm, m_getlights);
    lb = make_req(env, list, color);
    if (lb) {
        req = (*env)->CallObjectMethod(env, lb, m_lr_build);
        if (req) {
            (*env)->CallVoidMethod(env, g_session, m_reqlights, req);
            g_light_color = color;
            (*env)->DeleteLocalRef(env, req);
            ds4_led(env, color);
        }
        (*env)->DeleteLocalRef(env, lb);
    }
    if (list) (*env)->DeleteLocalRef(env, list);
    (*env)->DeleteLocalRef(env, lm);
    clr(env);
}

static void cancel_vib(JNIEnv *env) {
    int i;
    for (i = 0; i < g_nvib && i < 2; i++)
        if (g_vib[i] && m_vcancel) (*env)->CallVoidMethod(env, g_vib[i], m_vcancel);
}

static void release_dev(JNIEnv *env) {
    int i;
    for (i = 0; i < 2; i++) if (g_vib[i]) { (*env)->DeleteGlobalRef(env, g_vib[i]); g_vib[i] = 0; }
    if (g_session) { (*env)->DeleteGlobalRef(env, g_session); g_session = 0; g_light_color = 0; }
    if (g_dev) { (*env)->DeleteGlobalRef(env, g_dev); g_dev = 0; }
    g_nvib = 0; g_dev_id = -1;
}

__attribute__((section(".cave2"))) static int setup_dev(JNIEnv *env) {
    jintArray ids;
    jsize n, i;
    jint *arr;
    jclass idc;
    int chosen = -1;
    if (!init_ids(env)) return 0;
    idc = (*env)->FindClass(env, "android/view/InputDevice");
    ids = (jintArray)(*env)->CallStaticObjectMethod(env, idc, m_getdevids);
    if (!ids) { clr(env); return 0; }
    n = (*env)->GetArrayLength(env, ids);
    arr = (*env)->GetIntArrayElements(env, ids, 0);
    for (i = 0; i < n; i++) {
        jobject d = (*env)->CallStaticObjectMethod(env, idc, m_getdev, arr[i]);
        if (!d) { clr(env); continue; }
        jint src = (*env)->CallIntMethod(env, d, m_getsrc);
        (*env)->DeleteLocalRef(env, d);
        if ((src & 0x401) == 0x401 || (src & 0x1000010) == 0x1000010) { chosen = arr[i]; break; }
    }
    (*env)->ReleaseIntArrayElements(env, ids, arr, JNI_ABORT);
    (*env)->DeleteLocalRef(env, ids);
    if (chosen < 0) { clr(env); return 0; }
    {
        jobject dev = (*env)->CallStaticObjectMethod(env, idc, m_getdev, chosen);
        jobject vmgr, vids, lm, list;
        if (!dev) { clr(env); return 0; }
        g_dev = (*env)->NewGlobalRef(env, dev);
        g_dev_id = chosen;
        logv(chosen);
        vmgr = (*env)->CallObjectMethod(env, dev, m_getvmgr);
        if (vmgr) {
            vids = (*env)->CallObjectMethod(env, vmgr, m_getvids);
            if (vids) {
                jsize vn = (*env)->GetArrayLength(env, vids);
                jint *va = (*env)->GetIntArrayElements(env, vids, 0);
                int k = 0;
                for (i = 0; i < vn && k < 2; i++) {
                    jobject v = (*env)->CallObjectMethod(env, vmgr, m_getvib, va[i]);
                    if (v) { g_vib[k++] = (*env)->NewGlobalRef(env, v); (*env)->DeleteLocalRef(env, v); }
                }
                (*env)->ReleaseIntArrayElements(env, vids, va, JNI_ABORT);
                (*env)->DeleteLocalRef(env, vids);
                g_nvib = k;
            }
            (*env)->DeleteLocalRef(env, vmgr);
        }
        lm = (*env)->CallObjectMethod(env, dev, m_getlm);
        if (lm) {
            list = (*env)->CallObjectMethod(env, lm, m_getlights);
            if (list) {
                jint ln = (*env)->CallIntMethod(env, list, m_list_size);
                logv(ln);
                if (ln > 0 && m_reqlights) {
                    jobject lb = make_req(env, list, 0xFF2CC8FF);
                    if (lb) {
                        jobject req = (*env)->CallObjectMethod(env, lb, m_lr_build);
                        if (req) {
                            jobject sess = (*env)->CallObjectMethod(env, lm, m_opensession);
                            if (sess) {
                                (*env)->CallVoidMethod(env, sess, m_reqlights, req);
                                g_session = (*env)->NewGlobalRef(env, sess);
                                g_light_color = 0xFF2CC8FF;
                                logv(g_session != 0);
                                ds4_led(env, 0xFF2CC8FF);
                                (*env)->DeleteLocalRef(env, sess);
                            }
                            (*env)->DeleteLocalRef(env, req);
                        }
                        (*env)->DeleteLocalRef(env, lb);
                    }
                }
                (*env)->DeleteLocalRef(env, list);
            }
            (*env)->DeleteLocalRef(env, lm);
        }
        clr(env);
        (*env)->DeleteLocalRef(env, dev);
    }
    return 1;
}

static void set_vib(JNIEnv *env, int idx, int amp, int dur) {
    jobject eff;
    if (idx >= g_nvib || !g_vib[idx] || amp <= 0 || !m_oneshot || !m_vvib) return;
    eff = (*env)->CallStaticObjectMethod(env, (*env)->FindClass(env, "android/os/VibrationEffect"), m_oneshot, (jlong)dur, (jint)amp);
    if (eff) {
        (*env)->CallVoidMethod(env, g_vib[idx], m_vvib, eff);
        (*env)->DeleteLocalRef(env, eff);
    }
}

static void tick(void) {
    JNIEnv *env;
    i64 t;
    if (!get_env()) return;
    env = g_env;
    t = now_ms();
    if (!g_ds4_cls) ensure_ds4(env);
    if (!g_dev) {
        if (t - g_last_tick < 300) return;
        g_last_tick = t;
        if (setup_dev(env) && g_session) set_light(env, 0xFF2CC8FF);
        return;
    }
    if (t - g_last_tick > 2000) {
        jclass idc;
        jobject d;
        g_last_tick = t;
        idc = (*env)->FindClass(env, "android/view/InputDevice");
        d = idc ? (*env)->CallStaticObjectMethod(env, idc, m_getdev, g_dev_id) : 0;
        if (!d) { clr(env); release_dev(env); return; }
        (*env)->DeleteLocalRef(env, d);
    }
    if (g_battle_active && t - g_last_battle_ms > 1500) {
        g_battle_active = 0;
        g_have_p_hp = 0; g_have_e_hp = 0; g_last_p_id = 0; g_last_e_id = 0;
        if (g_rumble) { g_rumble = 0; ds4_stop(env); }
        set_light(env, 0xFF2CC8FF);
    }
    if (g_rumble && t - g_last_rumble > 140 && t - g_last_battle_vib > 380) {
        g_rumble = 0;
        ds4_stop(env);
        set_light(env, g_battle_active ? battle_color() : 0xFF2CC8FF);
    }
    clr(env);
}

void hook_tick(void) { tick(); }

void hook_sample(void) { if (!g_dbg) { g_dbg = 1; logv(101); } tick(); ((void (*)(void))tramp_sample)(); }
void hook_init(void) { if (!g_dbg) { g_dbg = 2; logv(102); } tick(); ((void (*)(void))tramp_init)(); }

void hook_sendvalue(u32 handle, struct VibVal v) {
    JNIEnv *env;
    int al, ah, amp;
    i64 t;
    (void)handle;
    if (!g_dbg) { g_dbg = 3; logv(103); }
    if (!get_env()) goto out;
    env = g_env;
    t = now_ms();
    al = (int)(v.ampLow * 255.0f + 0.5f);
    ah = (int)(v.ampHigh * 255.0f + 0.5f);
    if (al < 0) al = 0; if (al > 255) al = 255;
    if (ah < 0) ah = 0; if (ah > 255) ah = 255;
    amp = al > ah ? al : ah;
    if (amp <= 3) {
        if (g_rumble) {
            g_rumble = 0;
            ds4_stop(env);
            set_light(env, g_battle_active ? battle_color() : 0xFF2CC8FF);
        }
        clr(env);
        goto out;
    }
    g_last_rumble = t;
    {
        float fa = amp / 255.0f, d = fa - g_last_amp; if (d < 0) d = -d;
        if (!g_rumble || t - g_last_vibcall > 70 || d > 0.25f) {
            ds4_vib(env, ah > 3 ? ah : 0, al > 3 ? al : 0, 140,
                    g_battle_active ? battle_color() : 0xFF2CC8FF);
            g_last_vibcall = t;
            g_last_amp = fa;
            if (!g_rumble) { g_rumble = 1; if (!g_battle_active) set_light(env, 0xFFFF4FA3); }
        }
    }
    clr(env);
out:
    ((void (*)(u32, struct VibVal))tramp_sv)(handle, v);
}


static int hp_color_for(u32 cur, u32 max) {
    if (max == 0) return 0xFF2CC8FF;
    if (cur == 0) return 0xFFFF1A1A;
    if ((u64)cur * 2 > (u64)max) return 0xFF1EE65A;
    if ((u64)cur * 4 > (u64)max) return 0xFFFFC21A;
    return 0xFFFF2A2A;
}

__attribute__((section(".cave2"))) static void battle_hit(JNIEnv *env, int player, u32 dmg, u32 cur, u32 max) {
    i64 t = now_ms();
    int amp, dur, pct, small, large, color;
    pct = (max > 0) ? (int)((u64)dmg * 100 / max) : 0;
    if (pct > 100) pct = 100;
    if (player) {
        amp = 150 + pct * 2; if (amp > 255) amp = 255;
        dur = 140 + pct * 6; if (dur > 280) dur = 280;
        if (cur == 0) { amp = 255; dur = 360; }
        large = amp; small = (amp * 2) / 3;
    } else {
        amp = 95 + pct * 2; if (amp > 190) amp = 190;
        dur = 80 + pct * 4; if (dur > 150) dur = 150;
        small = amp; large = amp / 2;
    }
    color = battle_color();
    __android_log_print(4, "BDPHook", "hit p=%d dmg=%u cur=%u max=%u vib=%d/%d/%d",
                        player, dmg, cur, max, small, large, dur);
    ds4_vib(env, small, large, dur, color);
    g_last_battle_vib = t;
}

void hook_apply(u64 self, u64 party, u64 param, u64 isImmediate, u64 isUpPosition) {
    JNIEnv *env;
    u32 cur, max, id;
    int player;
    (void)party;
    ((void (*)(u64, u64, u64, u64, u64))tramp_apply)(self, party, param, isImmediate, isUpPosition);
    if (!self || !param) return;
    cur = *(volatile u32 *)(self + 0xD8);
    max = *(volatile u32 *)(self + 0xDC);
    id = *(volatile unsigned char *)(self + 0xE1);
    player = *(volatile unsigned char *)(self + 0xE2) & 1;
    g_last_battle_ms = now_ms();
    g_battle_active = 1;
    if (player) {
        if (get_env()) {
            env = g_env;
            if (!g_dev) setup_dev(env);
            g_hp_color = hp_color_for(cur, max);
            set_light(env, g_hp_color);
            if (g_have_p_hp && id == g_last_p_id && max == g_last_p_max &&
                max > 0 && cur < g_last_p_hp && g_last_p_hp <= g_last_p_max)
                battle_hit(env, 1, g_last_p_hp - cur, cur, max);
            clr(env);
        }
        g_last_p_hp = cur; g_last_p_max = max; g_last_p_id = id; g_have_p_hp = 1;
    } else {
        if (get_env()) {
            env = g_env;
            if (g_have_e_hp && id == g_last_e_id && max == g_last_e_max &&
                max > 0 && cur < g_last_e_hp && g_last_e_hp <= g_last_e_max)
                battle_hit(env, 0, g_last_e_hp - cur, cur, max);
            clr(env);
        }
        g_last_e_hp = cur; g_last_e_max = max; g_last_e_id = id; g_have_e_hp = 1;
    }
}

__attribute__((section(".cave2"))) void hook_ui(u64 self, float delta) {
    ((void (*)(u64, float))tramp_ui)(self, delta);
    g_last_battle_ms = now_ms();
    g_battle_active = 1;
}
