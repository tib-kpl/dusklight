#if defined(__ANDROID__)
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <jni.h>

#include "dusk/data.hpp"

extern "C" JNIEXPORT void JNICALL Java_dev_twilitrealm_dusk_DuskActivity_nativeWakeRenderer(
    JNIEnv*, jclass) {
    if (!SDL_WasInit(SDL_INIT_EVENTS)) {
        return;
    }
    // Surface readiness changes after SDL's resume callback. Wake SDL_WaitEvent once the
    // Android surface callbacks have finished, so Aurora can recheck its pause reasons.
    static const Uint32 wakeEvent = SDL_RegisterEvents(1);
    if (wakeEvent != 0) {
        SDL_Event event{};
        event.type = wakeEvent;
        SDL_PushEvent(&event);
    }
}

// The app-folder dialog (DuskActivity.chooseStorage) hands back the chosen volume here; the
// data manager persists it and migrates the data on the next start. Returns an error or null.
extern "C" JNIEXPORT jstring JNICALL Java_dev_twilitrealm_dusk_DuskActivity_nativeSetDataPath(
    JNIEnv* env, jclass, jstring path) {
    if (path == nullptr) {
        return env->NewStringUTF("Choose a folder.");
    }
    const char* chars = env->GetStringUTFChars(path, nullptr);
    std::string error;
    const bool ok = dusk::data::set_custom_data_path(chars, &error);
    env->ReleaseStringUTFChars(path, chars);
    return ok ? nullptr : env->NewStringUTF(error.c_str());
}
#endif
