#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
cd "$(dirname "$0")/.."
[[ $# == 2 ]]
. tools/metadata.sh
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
for archive in "$@"; do
    dest=$(mktemp -d "$tmp/unpacked.XXXXXXXX")
    dpkg-deb -x "$archive" "$dest"
    [[ -z $(dpkg-deb -f "$archive" Depends) && -z $(dpkg-deb -f "$archive" Pre-Depends) ]]
    so="$dest/System/Libraries/Calendars/$installed_name.so"
    [[ -s $so ]]
    { dpkg-deb -f "$archive" Depends Pre-Depends; readelf -dW "$so"; strings -a "$so"; } > "$tmp/deps"
    if grep -Ei 'libicu|icu-i18n|ucal_open|udat_format' "$tmp/deps"; then exit 1; fi
    cmp docs/GUIDE.pdf "$dest/System/Resources/Manuals/Calendars/$installed_name.pdf"
    make --no-print-directory verify-installed TEST_MODULE="$dest/System/Libraries/Calendars/$installed_name.so"
done
