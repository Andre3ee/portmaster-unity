/* up_ump.c: Google's consent (User Messaging Platform) and Mobile Ads start-up, answered for a handheld
 * with no Google Play services: consent is not required, no form is shown, the SDK reports itself
 * initialised with no adapters. Every listener is called, later, on the UI thread: a game that waits for
 * one before it loads its first scene (GoogleMobileAds Unity plugin) then goes on. No ad is ever loaded. */
#include "up_internal.h"

#include <stdlib.h>

#define M(c, n, s, f)   fj_method_define(c, n, s, 0, f, NULL)
#define SM(c, n, s, f)  fj_method_define(c, n, s, 1, f, NULL)
#define CLS(c)          fj_class_define(c, NULL)

#define UMP "com/google/android/ump/"
#define UMPF UMP "UserMessagingPlatform"
#define CI UMP "ConsentInformation"
#define CF UMP "ConsentForm"
#define RPB UMP "ConsentRequestParameters$Builder"
#define RP UMP "ConsentRequestParameters"
#define DSB UMP "ConsentDebugSettings$Builder"
#define DS UMP "ConsentDebugSettings"
#define PRIV CI "$PrivacyOptionsRequirementStatus"
#define ADS "com/google/android/gms/ads/"
#define INIT ADS "initialization/"

enum { CONSENT_NOT_REQUIRED = 1 };

H(h_self)  { return fj_l(self); }
H(h_void)  { return fj_v(); }
H(h_false) { return fj_z(0); }
H(h_true)  { return fj_z(1); }

struct call { jobject listener, arg; const char *method, *sig; };
static void run_call(void *p)
{
    struct call *c = p;
    fj_push_frame();
    up_log("consent/ads: calling %s", c->method);
    fj_call(c->listener, c->method, c->sig, c->arg);   /* "()V" listeners ignore arg */
    fj_pop_frame();
    fj_release(c->listener);
    if (c->arg) fj_release(c->arg);
    free(c);
}
static void post(jobject listener, const char *method, const char *sig, jobject arg)
{
    if (!listener) return;
    struct call *c = malloc(sizeof *c);
    if (!c) return;
    *c = (struct call){ fj_global(listener), arg ? fj_global(arg) : NULL, method, sig };
    looper_post(&L_ui, run_call, c, NULL, 0);
}

H(ump_info)      { return fj_l(fj_new_by_name(CI, NULL, NULL)); }
H(ci_request)    { post(a[2].l, "onConsentInfoUpdateSuccess", "()V", NULL); return fj_v(); }
H(ci_status)     { return fj_i(CONSENT_NOT_REQUIRED); }
H(ci_privacy)    { return fj_l(fj_new_by_name(PRIV, NULL, NULL)); }
H(priv_name)     { return fj_l(fj_string("NOT_REQUIRED")); }
/* loadAndShowConsentFormIfRequired / showPrivacyOptionsForm: dismissed at once, no error */
H(ump_dismiss)   { post(a[1].l, "onConsentFormDismissed", "(L" UMP "FormError;)V", NULL); return fj_v(); }
/* loadConsentForm: there is no form */
H(ump_load)
{
    post(a[2].l, "onConsentFormLoadFailure", "(L" UMP "FormError;)V", fj_new_by_name(UMP "FormError", NULL, NULL));
    return fj_v();
}
H(err_code)      { return fj_i(3); }            /* FormError.ErrorCode.INVALID_OPERATION */
H(err_message)   { return fj_l(fj_string("no consent form on this device")); }
H(rp_build)      { return fj_l(fj_new_by_name(RP, NULL, NULL)); }
H(ds_build)      { return fj_l(fj_new_by_name(DS, NULL, NULL)); }

/* com.google.unity.ump.UnityConsentForm, the Unity plugin's own Java class over UMP: it keeps the C#
 * callback given to its constructor and calls it when a form is dismissed (here at once, no error) */
#define UCF "com/google/unity/ump/UnityConsentForm"
#define UCB "com/google/unity/ump/UnityConsentFormCallback"
H(ucf_init)    { fj_set_obj(self, "callback", "L" UCB ";", a[1].l); return fj_v(); }
H(ucf_dismiss)
{
    post(fj_get_field(self, "callback", "L" UCB ";").l, "onConsentFormDismissed", "(L" UMP "FormError;)V", NULL);
    return fj_v();
}

H(ads_init)
{
    post(a[1].l, "onInitializationComplete", "(L" INIT "InitializationStatus;)V",
         fj_new_by_name(INIT "InitializationStatus", NULL, NULL));
    return fj_v();
}
H(ads_statusmap) { return fj_l(fj_new_by_name("java/util/HashMap", NULL, NULL)); }

void up_ump_register(void)
{
    CLS(UMPF); CLS(CI); CLS(CF); CLS(RP); CLS(RPB); CLS(DS); CLS(DSB); CLS(PRIV);
    CLS(UMP "FormError");
    CLS(CI "$OnConsentInfoUpdateSuccessListener");
    CLS(CI "$OnConsentInfoUpdateFailureListener");
    CLS(CF "$OnConsentFormDismissedListener");
    CLS(UMPF "$OnConsentFormLoadSuccessListener");
    CLS(UMPF "$OnConsentFormLoadFailureListener");

    SM(UMPF, "getConsentInformation", "(Landroid/content/Context;)L" CI ";", ump_info);
    SM(UMPF, "loadAndShowConsentFormIfRequired", "(Landroid/app/Activity;L" CF "$OnConsentFormDismissedListener;)V", ump_dismiss);
    SM(UMPF, "showPrivacyOptionsForm", "(Landroid/app/Activity;L" CF "$OnConsentFormDismissedListener;)V", ump_dismiss);
    SM(UMPF, "loadConsentForm", "(Landroid/content/Context;L" UMPF "$OnConsentFormLoadSuccessListener;L" UMPF "$OnConsentFormLoadFailureListener;)V", ump_load);

    M(CI, "requestConsentInfoUpdate", "(Landroid/app/Activity;L" RP ";L" CI "$OnConsentInfoUpdateSuccessListener;L" CI "$OnConsentInfoUpdateFailureListener;)V", ci_request);
    M(CI, "getConsentStatus", "()I", ci_status);
    M(CI, "canRequestAds", "()Z", h_true);
    M(CI, "isConsentFormAvailable", "()Z", h_false);
    M(CI, "getPrivacyOptionsRequirementStatus", "()L" PRIV ";", ci_privacy);
    M(CI, "reset", "()V", h_void);
    M(PRIV, "name", "()Ljava/lang/String;", priv_name);
    M(UMP "FormError", "getErrorCode", "()I", err_code);
    M(UMP "FormError", "getMessage", "()Ljava/lang/String;", err_message);

    M(RPB, "<init>", "()V", h_void);
    M(RPB, "setTagForUnderAgeOfConsent", "(Z)L" RPB ";", h_self);
    M(RPB, "setConsentDebugSettings", "(L" DS ";)L" RPB ";", h_self);
    M(RPB, "setAdMobAppId", "(Ljava/lang/String;)L" RPB ";", h_self);
    M(RPB, "build", "()L" RP ";", rp_build);
    M(DSB, "<init>", "(Landroid/content/Context;)V", h_void);
    M(DSB, "setDebugGeography", "(I)L" DSB ";", h_self);
    M(DSB, "addTestDeviceHashedId", "(Ljava/lang/String;)L" DSB ";", h_self);
    M(DSB, "setForceTesting", "(Z)L" DSB ";", h_self);
    M(DSB, "build", "()L" DS ";", ds_build);

    CLS(UCF); CLS(UCB);
    M(UCF, "<init>", "(Landroid/app/Activity;L" UCB ";)V", ucf_init);
    M(UCF, "loadAndShowConsentFormIfRequired", "()V", ucf_dismiss);
    M(UCF, "showPrivacyOptionsForm", "()V", ucf_dismiss);
    M(UCF, "show", "(L" CF ";)V", ucf_dismiss);

    /* Mobile Ads: the SDK's class (older plugins) and the Unity plugin's com.google.unity.ads.UnityMobileAds */
#define UMA "com/google/unity/ads/UnityMobileAds"
    CLS(UMA);
    SM(UMA, "initialize", "(Landroid/app/Activity;L" INIT "OnInitializationCompleteListener;)V", ads_init);
    SM(UMA, "setPlugin", "(Ljava/lang/String;)V", h_void);
    CLS(ADS "MobileAds");
    CLS(INIT "InitializationStatus");
    CLS(INIT "OnInitializationCompleteListener");
    SM(ADS "MobileAds", "initialize", "(Landroid/content/Context;L" INIT "OnInitializationCompleteListener;)V", ads_init);
    M(INIT "InitializationStatus", "getAdapterStatusMap", "()Ljava/util/Map;", ads_statusmap);
}
