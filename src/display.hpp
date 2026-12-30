// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "model.hpp"
#include "host.hpp"
#include "language.hpp"

namespace calendar {
inline void render(Text& t,Day j,const Date& d,Part part) {
    const bool local=language([](unsigned tag) {
        return tag==code('t','h') ? 1 : tag==code('e','n') ? 0 : -1;
    });
    if (part==dayPart) { t.number(d.day); return; }
    auto year=[&] {
        t.write(local ? "พ.ศ. " : "BE ");
        t.number(d.year);
    };
    if (part==yearPart) { year(); return; }
    static constexpr const char* months[] = {
        "January", "February", "March", "April",
        "May", "June", "July", "August",
        "September", "October", "November", "December"
    };
    static constexpr const char* weekdays[] = {
        "Monday", "Tuesday", "Wednesday", "Thursday",
        "Friday", "Saturday", "Sunday"
    };
    static constexpr const char* translated[] = {
        "มกราคม", "กุมภาพันธ์", "มีนาคม", "เมษายน",
        "พฤษภาคม", "มิถุนายน", "กรกฎาคม", "สิงหาคม",
        "กันยายน", "ตุลาคม", "พฤศจิกายน", "ธันวาคม"
    };
    static constexpr const char* names[] = {
        "วันจันทร์", "วันอังคาร", "วันพุธ", "วันพฤหัสบดี",
        "วันศุกร์", "วันเสาร์", "วันอาทิตย์"
    };
    const char* month=local ? translated[d.month-1] : label(MON_1+d.month-1,months[d.month-1]);
    if (part==monthPart) { t.write(month); return; }
    auto weekday=[&] {
        const int w=wrap(j,7);
        t.write(local ? names[w] : label(DAY_1+(w+1)%7,weekdays[w]));
    };
    if (part==fullPart) { weekday(); t.write(", "); }
    t.number(d.day); t.put(' '); t.write(month); t.put(' '); year();
}
} // namespace calendar
