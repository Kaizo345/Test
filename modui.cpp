#include <jni.h>
#include <android/log.h>
#include "button_png.h"   // made with: xxd -i button.png > button_png.h

#define LOG(...) __android_log_print(ANDROID_LOG_INFO, "modui", __VA_ARGS__)

// Button design: change these (pixels)
static const int BTN_W = 400, BTN_H = 120;
static const int BTN_X = 60,  BTN_Y = 60;   // from top-left

extern "C" JNIEXPORT void JNICALL
Java_com_mod_Overlay_show(JNIEnv* env, jclass cls, jobject activity) {
    // Decode the embedded PNG
    jbyteArray bytes = env->NewByteArray(button_png_len);
    env->SetByteArrayRegion(bytes, 0, button_png_len,
                            reinterpret_cast<const jbyte*>(button_png));
    jclass factory = env->FindClass("android/graphics/BitmapFactory");
    jobject bmp = env->CallStaticObjectMethod(factory,
        env->GetStaticMethodID(factory, "decodeByteArray",
                               "([BII)Landroid/graphics/Bitmap;"),
        bytes, 0, (jint)button_png_len);
    if (!bmp) { LOG("PNG decode failed"); return; }

    // ImageView used as the button
    jclass ivCls = env->FindClass("android/widget/ImageView");
    jobject iv = env->NewObject(ivCls,
        env->GetMethodID(ivCls, "<init>", "(Landroid/content/Context;)V"), activity);
    env->CallVoidMethod(iv, env->GetMethodID(ivCls, "setImageBitmap",
        "(Landroid/graphics/Bitmap;)V"), bmp);
    jclass stCls = env->FindClass("android/widget/ImageView$ScaleType");
    jobject fitXY = env->GetStaticObjectField(stCls, env->GetStaticFieldID(
        stCls, "FIT_XY", "Landroid/widget/ImageView$ScaleType;"));
    env->CallVoidMethod(iv, env->GetMethodID(ivCls, "setScaleType",
        "(Landroid/widget/ImageView$ScaleType;)V"), fitXY);

    // Click listener (the Overlay class itself)
    jobject listener = env->NewObject(cls, env->GetMethodID(cls, "<init>", "()V"));
    env->CallVoidMethod(iv, env->GetMethodID(ivCls, "setOnClickListener",
        "(Landroid/view/View$OnClickListener;)V"), listener);

    // Size and position
    jclass lpCls = env->FindClass("android/widget/FrameLayout$LayoutParams");
    jobject lp = env->NewObject(lpCls,
        env->GetMethodID(lpCls, "<init>", "(III)V"),
        BTN_W, BTN_H, 0x800033 /* Gravity.TOP | START */);
    env->CallVoidMethod(lp, env->GetMethodID(lpCls, "setMargins", "(IIII)V"),
                        BTN_X, BTN_Y, 0, 0);

    // Add on top of the game
    jclass actCls = env->GetObjectClass(activity);
    env->CallVoidMethod(activity, env->GetMethodID(actCls, "addContentView",
        "(Landroid/view/View;Landroid/view/ViewGroup$LayoutParams;)V"), iv, lp);
    LOG("button added");
}

extern "C" JNIEXPORT void JNICALL
Java_com_mod_Overlay_onClick(JNIEnv*, jobject, jobject) {
    LOG("button tapped");   // your create-player action goes here
}
