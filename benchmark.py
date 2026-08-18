#!/usr/bin/env python3
"""Compiles the benchmark plus all library sources (everything under
src/ except main.cpp, since both main.cpp and benchmark.cpp define
main() and can't be linked together) into out/benchmark."""

import glob
import subprocess
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
SRC_DIR = SCRIPT_DIR / "src"
BENCHMARK_DIR = SCRIPT_DIR / "benchmark"
INCLUDE_DIR = SCRIPT_DIR / "include"
OUT_DIR = SCRIPT_DIR / "out"

OUT_DIR.mkdir(exist_ok=True)

sources = [
    f for f in glob.glob(str(SRC_DIR / "**" / "*.cpp"), recursive=True)
    if Path(f).name != "main.cpp"
]
output = OUT_DIR / "benchmark"

command = [
    "g++", "-std=c++17", "-pthread", "-Wall", "-Wextra",
    "-I", str(INCLUDE_DIR),
    str(BENCHMARK_DIR / "benchmark.cpp"),
    *sources,
    "-o", str(output),
]

subprocess.run(command, check=True)
print(f"Build complete: binary written to {output}")
