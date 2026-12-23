#include <jni.h>
#include <stdint.h>

/* Puente JNI minimo para invocar BluetoothHidHost.sendData sin restricciones de API oculta. */
JNIEXPORT jboolean JNICALL Java_com_bpdpkg_Ds4Hid_nativeSendData(
        JNIEnv *env, jclass clazz, jobject proxy, jobject device, jstring report) {
    (void) clazz;
    if (proxy == NULL || device == NULL || report == NULL) {
        return JNI_FALSE;
    }
    jclass cls = (*env)->GetObjectClass(env, proxy);
    if (cls == NULL) {
        if ((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env);
        return JNI_FALSE;
    }
    jmethodID mid = (*env)->GetMethodID(env, cls, "sendData",
            "(Landroid/bluetooth/BluetoothDevice;Ljava/lang/String;)Z");
    if (mid == NULL) {
        if ((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env);
        (*env)->DeleteLocalRef(env, cls);
        return JNI_FALSE;
    }
    jboolean res = (*env)->CallBooleanMethod(env, proxy, mid, device, report);
    if ((*env)->ExceptionCheck(env)) {
        (*env)->ExceptionClear(env);
        res = JNI_FALSE;
    }
    (*env)->DeleteLocalRef(env, cls);
    return res;
}

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved) {
    (void) vm;
    (void) reserved;
    return JNI_VERSION_1_6;
}
