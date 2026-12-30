#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
temporary=$(mktemp -d "${TMPDIR:-/tmp}/ember-host-tests.XXXXXXXX")
trap 'rm -rf -- "$temporary"' EXIT

for name in test_manual test_drive test_profile; do
    "${CXX:-c++}" -std=c++17 -Wall -Wextra -I "$root" "$root/tests/$name.cpp" -o "$temporary/$name"
    "$temporary/$name"
    printf '%s passed\n' "$name"
done
