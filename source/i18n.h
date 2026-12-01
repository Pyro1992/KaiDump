#pragma once

#include <switch.h>
#include <string.h>

static inline bool lang_is_german(void) {
    static int cached = -1;
    if (cached != -1) return cached == 1;

    if (R_FAILED(setInitialize())) {
        cached = 0;
        return false;
    }

    u64 lang_code = 0;
    SetLanguage lang = SetLanguage_ENUS;
    if (R_SUCCEEDED(setGetSystemLanguage(&lang_code)) &&
        R_SUCCEEDED(setMakeLanguage(lang_code, &lang))) {
        cached = (lang == SetLanguage_DE) ? 1 : 0;
    } else {
        cached = 0;
    }

    setExit();
    return cached == 1;
}

static inline const char *tr_pick(const char *en, const char *de) {
    return lang_is_german() ? de : en;
}

#define TR(en, de) tr_pick((en), (de))
