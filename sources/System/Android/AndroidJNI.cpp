#ifdef __ANDROID__

#include <jni.h>
#include "Application/Application.h"
#include "Application/AppWindow.h"

extern "C" {

JNIEXPORT void JNICALL
Java_net_djdiskmachi_lgpt_1android_LgptSDLActivity_invalidateScreen(
    JNIEnv *env, jobject thiz) {
    // Handled on the SDL thread: new surface, full redraw
    SDL_Event event = {};
    event.type = SDL_WINDOWEVENT;
    event.window.event = SDL_WINDOWEVENT_SIZE_CHANGED;
    SDL_PushEvent(&event);
    }
    }

#endif // __ANDROID__
