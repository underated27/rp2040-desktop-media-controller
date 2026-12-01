#!/usr/bin/env python3
"""Compile and run the native C tests without Pico SDK dependencies."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
SOURCES = [
    "tests/test_main.c", "tests/test_debounce.c", "tests/test_encoder.c",
    "tests/test_mode_manager.c", "tests/test_control_mapping.c",
    "tests/test_event_queue.c", "tests/test_hid_logic.c",
    "src/input/debounce.c", "src/input/encoder.c",
    "src/application/mode_manager.c", "src/application/control_mapping.c",
    "src/application/event_queue.c",
]

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cc", default=os.environ.get("CC"),
                        help="Compiler executable/path (default: CC, cc, gcc, clang)")
    args = parser.parse_args()
    compiler = args.cc or next((shutil.which(c) for c in ("cc", "gcc", "clang")
                               if shutil.which(c)), None)
    if not compiler or not shutil.which(compiler):
        parser.error("No C compiler found. Install GCC/Clang or supply --cc PATH.")
    build = ROOT / "build-host"
    build.mkdir(exist_ok=True)
    executable = build / ("test_runner.exe" if os.name == "nt" else "test_runner")
    command = [compiler, "-Wall", "-Wextra", "-Werror", "-std=c11", "-I.",
               "-Isrc", *SOURCES, "-o", str(executable)]
    print("Compiling tests with", compiler, flush=True)
    result = subprocess.run(command, cwd=ROOT, check=False)
    if result.returncode:
        return result.returncode
    return subprocess.run([str(executable)], cwd=ROOT, check=False).returncode

if __name__ == "__main__":
    sys.exit(main())
