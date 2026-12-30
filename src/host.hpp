// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "core.hpp"
#include <infiltratr/utf8.h>
#include <langinfo.h>
#pragma weak nl_langinfo

namespace calendar {
inline const char* label(nl_item item,const char* fallback) {
    if (nl_langinfo) {
        const char* s=nl_langinfo(item);
        if (s && *s) {
            size_t n=0;
            while (n<INFILTRATR_TEMPORAL_CALENDAR_TEXT_CAPACITY && s[n]) ++n;
            if (n<INFILTRATR_TEMPORAL_CALENDAR_TEXT_CAPACITY && infiltratr_utf8_validate(s,n))
                return s;
        }
    }
    return fallback;
}
} // namespace calendar
