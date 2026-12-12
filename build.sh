#!/bin/bash

set -eu
cd "$(dirname "$0")"

# usage: ./build.sh <service...> [release]
#   ./build.sh lights
#   ./build.sh lights admiral release
#   ./build.sh all release

for arg in "$@"; do declare $arg='1'; done

if [[ "${release:-0}" == "1" ]]; then cc_opt="-O2 -DBUILD_DEBUG=0"; go_opt="-ldflags=-s -w"; echo "[release mode]"
else                                  cc_opt="-O0 -g -DBUILD_DEBUG=1"; go_opt="-gcflags=all=-N -l"; echo "[debug mode]"
fi

cc_flags="-std=gnu99 -Wall -Wextra -I./lib/c -I/opt/homebrew/include ${cc_opt}"
cc_link="-L/opt/homebrew/lib"


mkdir -p build

# C Services
if [[ "${lights:-0}" == "1" || "${all:-0}" == "1" ]]; then
  echo "[lights]"
  clang ${cc_flags} src/lights/lights_main.c ${cc_link} -lm -o build/lights
fi
if [[ "${laitt:-0}" == "1" || "${all:-0}" == "1" ]]; then
  echo "[laitt]"
  clang ${cc_flags} src/laitt/laitt_main.c ${cc_link} -lmosquitto -lm -o build/laitt
fi
if [[ "${frisk:-0}" == "1" || "${all:-0}" == "1" ]]; then
  echo "[frisk]"
  clang ${cc_flags} src/frisk/frisk_main.c ${cc_link} -lm -o build/frisk
fi
if [[ "${s2:-0}" == "1" || "${all:-0}" == "1" ]]; then
  echo "[s2]"
  clang ${cc_flags} src/s2/s2_main.c ${cc_link} -lm -o build/s2
fi

# Go Services (modules listed in go.work)
if [[ "${gibson:-0}" == "1" || "${all:-0}" == "1" ]]; then
  echo "[gibson]"
  go build "${go_opt}" -o build/gibson ./src/gibson
fi

# Python Services
if [[ "${archimedes:-0}" == "1" || "${all:-0}" == "1" ]]; then
  echo "[archimedes]"
  cp src/archimedes/archimedes build/archimedes
fi
