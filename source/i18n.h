#pragma once

#include <switch.h>
#include <string.h>

void log_line(const char *format, ...);

static inline bool lang_is_german(void) {
    static int cached = -1;
    if (cached != -1) return cached == 1;

    Result init_rc = setInitialize();
    if (R_FAILED(init_rc)) {
        log_line("i18n: setInitialize failed rc=0x%08x", init_rc);
        cached = 0;
        return false;
    }

    u64 lang_code = 0;
    SetLanguage lang = SetLanguage_Total;
    bool is_de = false;

    Result get_rc = setGetSystemLanguage(&lang_code);
    Result make_rc = R_SUCCEEDED(get_rc) ? setMakeLanguage(lang_code, &lang) : get_rc;

    char buf[9] = {0};
    memcpy(buf, &lang_code, 8);

    log_line("i18n: get_rc=0x%08x make_rc=0x%08x lang_code=0x%016llx ascii='%s' lang=%d",
             get_rc, make_rc, (unsigned long long)lang_code, buf, (int)lang);

    if (R_SUCCEEDED(make_rc) && lang == SetLanguage_DE) {
        is_de = true;
    }
    if (lang_code == (u64)SetLanguage_DE) {
        is_de = true;
    }
    if (strncasecmp(buf, "de", 2) == 0) {
        is_de = true;
    }

    setExit();
    cached = is_de ? 1 : 0;
    return cached == 1;
}

static inline const char *tr_pick(const char *en, const char *de) {
    return lang_is_german() ? de : en;
}

#define TR(en, de) tr_pick((en), (de))
