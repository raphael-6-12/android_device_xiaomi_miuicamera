/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * libmiaqshim.so for raphael's MIUI 12.5 libmialgoengine.so.
 *
 * SurfaceWrapper::enqueueBuffer() queues the output buffer while it is still
 * CPU-locked; AHardwareBuffer_unlock() (cache clean) only runs later, from
 * ~MiaImage(). The buffer is cached (SW_*_OFTEN), so the camera HAL's JPEG
 * encoder read stale memory: photos came out as smeared colour bands.
 *
 * The engine's ANativeWindow_queueBuffer import is renamed to
 * ANativeWindow_queueBufMia and its libhardware.so DT_NEEDED to
 * libmiaqshim.so (same lengths, .dynstr only). This unlocks the buffer
 * first and then queues it. The later unlock from ~MiaImage() fails
 * harmlessly because the buffer is no longer locked.
 */
#include <android/hardware_buffer.h>
#include <log/log.h>
#include <system/window.h>
#include <vndk/window.h>

__attribute__((visibility("default"))) int ANativeWindow_queueBufMia(ANativeWindow* window,
                                                                      ANativeWindowBuffer* buffer,
                                                                      int fenceFd) {
    AHardwareBuffer* ahb = ANativeWindowBuffer_getHardwareBuffer(buffer);
    if (ahb) {
        int ret = AHardwareBuffer_unlock(ahb, NULL);
        if (ret) {
            __android_log_print(ANDROID_LOG_WARN, "miaqshim", "unlock before queue: %d", ret);
        }
    }
    return ANativeWindow_queueBuffer(window, buffer, fenceFd);
}
