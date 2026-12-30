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
    make --no-print-directory verify-installed TEST_MODULE="$dest/System/Resources/Calendars/$name.so"
done
