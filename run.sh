#!/usr/bin/env bash
# Convenience script to run a compiled class from out/.
# Placeholder: no runnable entry point (e.g. a Main class) exists yet.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OUT_DIR="$SCRIPT_DIR/out"

MAIN_CLASS="${1:-}"

if [[ -z "$MAIN_CLASS" ]]; then
    echo "Usage: ./run.sh <fully.qualified.MainClass>"
    echo "(No default entry point exists yet — this is a placeholder script.)"
    exit 1
fi

java -cp "$OUT_DIR" "$MAIN_CLASS"
