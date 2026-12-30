// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <stddef.h>
namespace calendar {
// Reject overlong sequences, surrogate encodings and non-scalar values.
inline bool valid_utf8(const char *s, size_t count) noexcept {
    for (size_t i = 0; i < count;) {
        unsigned lead = static_cast<unsigned char>(s[i++]);
        if (lead < 128) continue;
        if (lead < 194 || lead > 244) return false;
        unsigned tail = lead < 224 ? 1 : lead < 240 ? 2 : 3;
        if (count - i < tail) return false;
        unsigned point = lead & (63U >> tail);
        for (unsigned j = 0; j < tail; ++j) {
            unsigned b = static_cast<unsigned char>(s[i++]);
            if (b < 128 || b >= 192) return false;
            point = point * 64 + b - 128;
        }
        if ((tail == 2 && point < 2048) || (tail == 3 && point < 65536)
            || (point >= 0xd800 && point <= 0xdfff) || point > 0x10ffff) return false;
    }
    return true;
}
}
