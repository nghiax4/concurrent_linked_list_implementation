#!/usr/bin/env python3
"""Compiles all C++ sources under src/ into out/."""

import glob
import subprocess
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
SRC_DIR = SCRIPT_DIR / "src"
INCLUDE_DIR = SCRIPT_DIR / "include"
OUT_DIR = SCRIPT_DIR / "out"

OUT_DIR.mkdir(exist_ok=True)

sources = glob.glob(str(SRC_DIR / "**" / "*.cpp"), recursive=True)
output = OUT_DIR / "concurrent_linked_list"

command = [
    "g++", "-std=c++17", "-pthread", "-Wall", "-Wextra",
    "-I", str(INCLUDE_DIR),
    *sources,
    "-o", str(output),
]

subprocess.run(command, check=True)
print(f"Build complete: binary written to {output}")
