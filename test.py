#!/usr/bin/env python3
"""Compiles the smoke test plus all library sources (everything under
src/ except main.cpp, since both main.cpp and smoke_test.cpp define
main() and can't be linked together) into out/smoke_test."""

import glob
import subprocess
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
SRC_DIR = SCRIPT_DIR / "src"
TEST_DIR = SCRIPT_DIR / "test"
INCLUDE_DIR = SCRIPT_DIR / "include"
OUT_DIR = SCRIPT_DIR / "out"

OUT_DIR.mkdir(exist_ok=True)

sources = [
    f for f in glob.glob(str(SRC_DIR / "**" / "*.cpp"), recursive=True)
    if Path(f).name != "main.cpp"
]
output = OUT_DIR / "smoke_test"

command = [
    "g++", "-std=c++17", "-pthread", "-Wall", "-Wextra",
    "-I", str(INCLUDE_DIR),
    str(TEST_DIR / "smoke_test.cpp"),
    *sources,
    "-o", str(output),
]

subprocess.run(command, check=True)
print(f"Build complete: binary written to {output}")
