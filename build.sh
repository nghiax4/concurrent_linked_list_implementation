#!/usr/bin/env bash
# Compiles all Java sources under src/ into out/.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SRC_DIR="$SCRIPT_DIR/src"
OUT_DIR="$SCRIPT_DIR/out"

mkdir -p "$OUT_DIR"

find "$SRC_DIR" -name '*.java' -print0 | xargs -0 javac -d "$OUT_DIR"

echo "Build complete: classes written to $OUT_DIR"
