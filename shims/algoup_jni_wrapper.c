/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * libcamera_algoup_jni.xiaomi.so for raphael: MiuiCamera 6 loads this name
 * for com.xiaomi.engine.MiCamAlgoInterfaceJNI. raphael's own MIUI 12.5 JNI
 * (libcom.xiaomi.camera.algojni.so, NEEDED below) matches raphael's
 * libmialgoengine.so and provides every native except the three newer ones
 * here. ART resolves natives with dlsym() on this library's handle, which
 * also searches its DT_NEEDED libraries.
 *
 * getVersionCode() 0 makes TaskSession.quickFinish() take the old flush
 * path, so quickFinish() is not called; preProcess() has no counterpart in
 * the old engine.
 */
#include <dlfcn.h>
#include <jni.h>
#include <log/log.h>
#include <vndksupport/linker.h>

/*
 * The MIUI 12.5 JNI dlopen()s /vendor/lib64/libmialgoengine.so itself. It is
 * loaded as a public system library, in the default namespace, which cannot
 * open vendor libraries. Its dlopen import is renamed to rcdlop (in .dynstr,
 * same length), so it lands here and the engine is opened in the sphal
 * namespace like the newer JNI does with android_load_sphal_library().
 */
__attribute__((visibility("default"))) void* rcdlop(const char* path, int flags) {
    void* h = android_load_sphal_library(path, flags);
    if (!h) {
        const char* err = dlerror();
        __android_log_print(ANDROID_LOG_ERROR, "algoup_jni_wrapper",
                            "sphal load of %s failed: %s", path, err ? err : "?");
    }
    return h;
}

JNIEXPORT jint JNICALL Java_com_xiaomi_engine_MiCamAlgoInterfaceJNI_getVersionCode(JNIEnv* env,
                                                                                  jclass clazz) {
    (void)env;
    (void)clazz;
    return 0;
}

JNIEXPORT jint JNICALL Java_com_xiaomi_engine_MiCamAlgoInterfaceJNI_preProcess(JNIEnv* env,
                                                                              jclass clazz,
                                                                              jlong session,
                                                                              jobject data) {
    (void)env;
    (void)clazz;
    (void)session;
    (void)data;
    return 0;
}

JNIEXPORT jint JNICALL Java_com_xiaomi_engine_MiCamAlgoInterfaceJNI_quickFinish(
        JNIEnv* env, jclass clazz, jlong session, jlong timestamp, jboolean flag) {
    (void)env;
    (void)clazz;
    (void)session;
    (void)timestamp;
    (void)flag;
    return 0;
}

JNIEXPORT void JNICALL Java_com_xiaomi_engine_MiCamAlgoInterfaceJNI_dumpGcov(JNIEnv* env,
                                                                            jclass clazz) {
    (void)env;
    (void)clazz;
}
