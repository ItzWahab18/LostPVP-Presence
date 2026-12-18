#include <jni.h>
#include <android/log.h>
#include <memory>
#include <string>

#define DISCORDPP_IMPLEMENTATION
#include "discordpp.h"

#define TAG "LostPVP"

static std::shared_ptr<discordpp::Client> g_client;

static std::string toStd(JNIEnv *env, jstring s) {
    const char *c = env->GetStringUTFChars(s, nullptr);
    std::string out(c ? c : "");
    if (c) env->ReleaseStringUTFChars(s, c);
    return out;
}

extern "C" JNIEXPORT void JNICALL
Java_com_lostpvp_presence_MainActivity_nativeStart(JNIEnv *env, jobject, jlong appId,
                                                   jstring details, jstring state) {
    std::string d = toStd(env, details);
    std::string s = toStd(env, state);

    if (!g_client) {
        g_client = std::make_shared<discordpp::Client>();
        g_client->SetApplicationId(static_cast<uint64_t>(appId));
    }

    discordpp::Activity activity;
    activity.SetType(discordpp::ActivityTypes::Playing);
    activity.SetName("LostPVP");
    activity.SetDetails(d);
    activity.SetState(s);

    discordpp::ActivityAssets assets;
    assets.SetLargeImage("lostpvp_logo");
    assets.SetLargeText("LostPVP");
    activity.SetAssets(assets);

    g_client->UpdateRichPresence(activity, [](discordpp::ClientResult result) {
        if (result.Successful()) {
            __android_log_print(ANDROID_LOG_INFO, TAG, "Rich Presence updated");
        } else {
            __android_log_print(ANDROID_LOG_ERROR, TAG, "Rich Presence failed: %s",
                                result.Error().c_str());
        }
    });
}

extern "C" JNIEXPORT void JNICALL
Java_com_lostpvp_presence_MainActivity_nativeTick(JNIEnv *, jobject) {
    discordpp::RunCallbacks();
}

extern "C" JNIEXPORT void JNICALL
Java_com_lostpvp_presence_MainActivity_nativeStop(JNIEnv *, jobject) {
    if (g_client) {
        g_client->ClearRichPresence();
        discordpp::RunCallbacks();
    }
}
