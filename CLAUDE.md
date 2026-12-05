# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this repository is

Educational C debugging labs for Linux developers: small, intentionally **buggy** programs that
teach real-world debugging with GDB, Valgrind, AddressSanitizer, strace, and systemd/journalctl.
It is a teaching curriculum, not an application — the "product" is the lab exercises and their prose.

## Build, run, and debug

There is **no top-level build system, test suite, or lint**. Each lab is an independent CMake
project that builds `buggy` + `fixed` from its own `CMakeLists.txt`.

```bash
cd labs/01-segfault-gdb
cmake -B build            # configure
cmake --build build       # build both executables
./build/buggy             # observe the failure
```

To build every lab at once:

```bash
for d in labs/*/; do (cd "$d" && cmake -B build && cmake --build build); done
```

"Testing" a lab is manual: run the buggy binary under that lab's tool to reproduce the fault, then
run `fixed` to confirm the corrected behavior. See each lab's README for exact commands (e.g.
`gdb ./build/buggy`, `valgrind --leak-check=full --show-leak-kinds=all ./build/buggy`).

Build type is `Debug` by default (`-g -O0`). Each `CMakeLists.txt` adds `-Wall -Wextra -Wpedantic`;
lab 03 also adds `-fsanitize=address -fno-omit-frame-pointer`.

## Architecture

- `labs/<NN>-<topic>-<tool>/` — one self-contained lab per directory, each containing:
  - `buggy.c` or `buggy.cpp` — the program with the intentional defect
  - `fixed.c` or `fixed.cpp` — the corrected version
  - `CMakeLists.txt` — builds both into executables named `buggy` and `fixed` (under `build/`)
  - `README.md` — the full teaching material (bug description, build/run steps, debug workflow, root cause, key lesson)
- `README.md` — Simplified Chinese (the default/primary); `README.en.md` — English translation.
- `LICENSE` — MIT.

The `buggy`/`fixed` binary pair per directory is the core convention. Compiled executables are
build artifacts, not source (see `labs/01-segfault-gdb/.gitignore`).

## Conventions

- Labs 01-03 currently use **C (C11)**. Lab 04 uses **C++ (C++17)** to teach `std::thread` and `std::mutex`; the repository name refers to C/C++ broadly.
- Every `.c` file carries an SPDX header (`SPDX-License-Identifier: MIT`) with an "Ava Info Conseils" author block.
- Documentation is bilingual. When you add or change README/lab prose, update both `README.md` (中文) and `README.en.md` (English).
- New labs: create `labs/<NN>-<topic>-<tool>/` and mirror the existing lab's structure and README sections. Labs 05 (strace) and 06 (systemd + journalctl) are planned in the README but not yet created.
- A unifying 7-step debugging methodology underlies every lab: reproduce → observe symptoms → gather evidence → hypothesize → pick a tool → verify root cause → document the fix.
