#!/usr/bin/env bash
# Compiles all C++ sources under src/ into out/.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SRC_DIR="$SCRIPT_DIR/src"
INCLUDE_DIR="$SCRIPT_DIR/include"
OUT_DIR="$SCRIPT_DIR/out"

mkdir -p "$OUT_DIR"

g++ -std=c++17 -pthread -Wall -Wextra \
    -I"$INCLUDE_DIR" \
    $(find "$SRC_DIR" -name '*.cpp') \
    -o "$OUT_DIR/concurrent_linked_list"

echo "Build complete: binary written to $OUT_DIR/concurrent_linked_list"
