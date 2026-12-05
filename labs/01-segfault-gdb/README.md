# Lab 01 - Segmentation Fault with GDB

## Objective

This lab introduces a classic C debugging scenario: a segmentation fault caused by dereferencing a `NULL` pointer.

It teaches two complementary debugging workflows:

- **Live debugging** with GDB — run the program under the debugger and watch it crash.
- **Post-mortem debugging** with `coredumpctl` — inspect the core dump after the program has already crashed.

In both cases you will reproduce the crash, read the backtrace, inspect the invalid pointer, and compare the buggy version with the fixed version.

## Bug description

The program stores a small list of devices and searches for a device with a specific ID.

In the buggy version, the requested device does not exist. The search function returns `NULL`, but the program tries to access the device anyway, causing a segmentation fault.

## Files

```text
buggy.c        - Program with an intentional NULL pointer dereference
fixed.c        - Corrected version with proper NULL checking
CMakeLists.txt - Builds both versions
```

## Build

```bash
cmake -B build
cmake --build build
```

This creates two executables under `build/`:

```text
build/buggy
build/fixed
```

The default build type is `Debug` (`-g -O0`), so the binaries carry debug symbols. This is what lets GDB and `coredumpctl` resolve addresses to function names and line numbers.

## Run the buggy program

```bash
./build/buggy
```

Expected result:

```text
Looking for device with id 42...
Segmentation fault
```

The exact output may vary depending on your system (some systems may print `Segmentation fault (core dumped)`).

## Debug with GDB (live debugging)

This workflow launches the program under GDB and inspects the crash as it happens.

### Step 1 — Start GDB

```bash
gdb ./build/buggy
```

### Step 2 — Run the program

Inside GDB:

```gdb
run
```

The program crashes with a `SIGSEGV`. GDB stops at the faulting instruction.

### Step 3 — Read the backtrace

```gdb
bt
```

You should see that the crash happens inside `print_device_report`, called from `main`:

```text
#0  print_device_report (device=0x0) at buggy.c:35
#1  main () at buggy.c:55
```

### Step 4 — Inspect the current frame

```gdb
frame 0
```

This switches to the faulting frame (`#0`).

### Step 5 — Print the pointer value

```gdb
print device
```

Expected result:

```text
$1 = (DeviceStatus *) 0x0
```

This means `device` is `NULL`.

### Step 6 — Inspect the source

```gdb
list
```

Shows the source around the crash. The fault is at:

```c
printf("Device name: %s\n", device->name);
```

### Step 7 — Quit GDB

```gdb
quit
```

## Debug with coredumpctl (post-mortem debugging)

On a systemd-based Linux, a crashing program's core dump is captured by `systemd-coredump`. `coredumpctl` lets you list and inspect those dumps afterwards, without needing to run the program under the debugger.

### Prerequisites

Install `systemd-coredump` once, then enable core dumps in each shell that runs the crashing program:

```bash
sudo apt install -y systemd-coredump   # install once
ulimit -c unlimited                    # enable core dumps in this shell
```

> **Important:** `ulimit -c` defaults to `0`, which disables core dumps entirely — the kernel will not generate one and `coredumpctl list` will stay empty. Set it to `unlimited` before running the crashing program.

### Step 1 — Build and run the buggy program

```bash
cd labs/01-segfault-gdb
cmake -B build && cmake --build build
ulimit -c unlimited
./build/buggy
```

The program crashes. The shell reports `Segmentation fault (core dumped)`.

### Step 2 — List captured crashes

```bash
coredumpctl list
```

You should see an entry for `build/buggy` with signal `SIGSEGV`. Note its PID (e.g. `97949`).

### Step 3 — Inspect the crash metadata

```bash
coredumpctl info 97949
```

This shows the signal (`Signal: 11 (SEGV)`), timestamp, executable path, and where the core is stored.

> **Note:** the "Stack trace" in this output shows raw addresses (e.g. `+ 0x93c`) with `n/a` for function names — it is **not** symbol-resolved. Use the next step to get real function names.

### Step 4 — Open the core dump in GDB

```bash
coredumpctl debug 97949
```

This launches GDB with both the executable and the core dump, so addresses are resolved to function names and line numbers. Inside GDB:

```gdb
bt            # full backtrace with function names and line numbers
frame 0       # switch to the faulting frame
print device  # inspect the pointer — expect 0x0
```

Expected backtrace:

```text
#0  print_device_report (device=0x0) at buggy.c:35
#1  main () at buggy.c:55
```

To run a single command non-interactively (e.g. in a script), pass GDB arguments via `-A`:

```bash
coredumpctl debug -A "-batch -ex bt" 97949
```

### Alternative — export the core file

```bash
coredumpctl dump 97949 -o core
gdb ./build/buggy core
```

Useful when you want to keep the core file for later analysis.

## Root cause

The function `find_device()` returns `NULL` when it does not find a matching device.

In `buggy.c`, the return value is used without checking it:

```c
DeviceStatus *device = find_device(devices, device_count, requested_id);
print_device_report(device);
```

If `device` is `NULL`, calling `print_device_report(device)` leads to invalid memory access.

## Run the fixed program

```bash
./build/fixed
```

Expected result:

```text
Looking for device with id 42...
Error: device with id 42 was not found.
```

The fixed version checks whether the pointer is `NULL` before using it.

## Clean build files

```bash
rm -rf build
```

## Key lesson

A segmentation fault is often caused by accessing memory that the program does not own.

Two complementary workflows reach the same root cause:

1. **Live (GDB):** reproduce the crash under GDB, use `bt` to find where it crashed, and inspect variables near the fault.
2. **Post-mortem (coredumpctl):** `coredumpctl list` to find the crash, `coredumpctl info` for metadata, then `coredumpctl debug` to open the core in GDB and run the same `bt` / `frame` / `print` commands.

In both cases the debugging method is the same: locate the fault, identify the invalid pointer, and fix the root cause rather than just the symptom.
