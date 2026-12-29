#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
export LC_ALL=C LANGUAGE=en
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
g++ -std=c++17 -Wall -Wextra -Werror -Icommon/include common/calendar-tools/provider_check.cpp -ldl -o "$work/check"
test "$#" -eq 2
for deb in "$@"; do
    root=$(mktemp -d "$work/root.XXXXXXXX")
    dpkg-deb -x "$deb" "$root"
    so="$root/System/Resources/Calendars/Buddhist Era Calendar.so"
    test -s "$so"
    dpkg-deb -f "$deb" Depends Pre-Depends > "$work/deps"
    readelf -dW "$so" >> "$work/deps"
    strings -a "$so" >> "$work/deps"
    if grep -Ei 'libicu|icu-i18n|ucal_open|udat_format' "$work/deps"; then exit 1; fi
    runner=("$work/check" "$so" "buddhist" "Buddhist Era Calendar" calendar_format 2460311)
    "${runner[@]}" 5 512 true "Monday, 1 January BE 2567" 25
    "${runner[@]}" 5 2 false "" 0
    "${runner[@]}" 0 512 false "" 0
    echo "Verified native date display and no ICU dependency in $deb"
done
