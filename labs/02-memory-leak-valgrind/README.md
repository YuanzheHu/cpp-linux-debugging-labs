# Lab 02 - Memory Leak with Valgrind

## Objective

This lab introduces memory leak detection in C using Valgrind.

It teaches two ways to run the analysis:

- **Manual** — invoke `valgrind` directly on a built executable.
- **Automated** — register the executables as CTest tests and run `ctest -T memcheck`.

In both cases the goal is to detect memory that was allocated but never released, identify where the allocation happened, and understand why the program appears to work while still being incorrect.

## Bug description

The program simulates loading device readings from an embedded or IoT system.

The function `load_device_readings()` allocates memory dynamically with `malloc()` and returns it to the caller.

The program uses the allocated memory correctly, but never releases it with `free()`.

The program finishes without crashing, but Valgrind reports a memory leak.

## Files

```text
buggy.c        - Program with an intentional memory leak
fixed.c        - Corrected version with proper memory cleanup
CMakeLists.txt - Builds both versions and registers CTest tests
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

## Run the buggy program normally

```bash
./build/buggy
```

Expected result:

```text
Loading device readings...

Device readings:
- temperature-sensor: 22.50°C, battery 87%
- door-sensor: 19.00°C, battery 64%
- humidity-sensor: 24.10°C, battery 92%

Report completed.
```

The program appears to work correctly — a memory leak does not crash or visibly misbehave on a short run.

## Run with Valgrind (manual)

```bash
valgrind --leak-check=full --show-leak-kinds=all ./build/buggy
```

Expected result (abridged):

```text
     HEAP SUMMARY:
         in use at exit: 168 bytes in 1 blocks
       total heap usage: 2 allocs, 1 frees, 1,192 bytes allocated
    
     168 bytes in 1 blocks are definitely lost in loss record 1 of 1
        at 0x4885250: malloc (in /usr/libexec/valgrind/vgpreload_memcheck-arm64-linux.so)
        by 0x1089C3: load_device_readings (buggy.c:28)
        by 0x108BE7: main (buggy.c:73)
    
     LEAK SUMMARY:
        definitely lost: 168 bytes in 1 blocks
        indirectly lost: 0 bytes in 0 blocks
          possibly lost: 0 bytes in 0 blocks
        still reachable: 0 bytes in 0 blocks
             suppressed: 0 bytes in 0 blocks
    
     ERROR SUMMARY: 1 errors from 1 contexts (suppressed: 0 from 0)
```

The exact byte counts vary by compiler and platform. The important part is `definitely lost`.

## Valgrind flags explained

| Flag | Effect |
|---|---|
| `--leak-check=full` | Perform a full leak search at exit (`summary` is the default and faster; `no` disables it) |
| `--show-leak-kinds=all` | Report every leak category (default hides `indirectly lost` and `still reachable`) |
| `--track-origins=yes` | Track the origin of uninitialised values (slower, more detail for invalid reads) |
| `-s` | Also print a list of detected errors and suppressions |
| `--error-exitcode=1` | Exit with code 1 if any errors were found (useful in CI scripts) |

## Reading the leak summary

Valgrind classifies leaked memory into five categories:

| Category | Meaning |
|---|---|
| `definitely lost` | Allocated, and no pointer to it remains — a definite leak |
| `indirectly lost` | Lost only because the block that pointed to it was itself lost |
| `possibly lost` | A pointer to the interior of the block remains — may or may not be a leak |
| `still reachable` | A pointer still exists at exit (not strictly a leak, but often worth freeing) |
| `suppressed` | Hidden by a suppression rule |

For most programs the actionable one is `definitely lost` — it points to memory you allocated and can no longer reach.

## Run with Valgrind via CTest (automated)

Valgrind is a runtime tool, not a compiler flag, so it is not "configured" at build time. CMake's integration point is **CTest**, via its `memcheck` mode.

The lab's `CMakeLists.txt` registers both executables as tests:

```cmake
include(CTest)
add_test(NAME buggy_run COMMAND buggy)
add_test(NAME fixed_run COMMAND fixed)
```

> `include(CTest)` (not just `enable_testing()`) is required — it generates the Dart configuration that `ctest -T memcheck` reads.

### Step 1 — Configure with the memory checker

```bash
cmake -B build \
  -DMEMORYCHECK_COMMAND=/usr/bin/valgrind \
  -DMEMORYCHECK_COMMAND_OPTIONS="--leak-check=full --show-leak-kinds=all"
```

- `MEMORYCHECK_COMMAND` — path to the memory checker (valgrind here).
- `MEMORYCHECK_COMMAND_OPTIONS` — extra arguments; without it CTest runs a bare `valgrind <exe>`, which still reports `definitely lost` blocks but omits the full HEAP/LEAK summary.

### Step 2 — Build and run memcheck

```bash
cmake --build build
ctest --test-dir build -T memcheck
```

Expected result:

```text
    Start 1: buggy_run
1/2 MemCheck #1: buggy_run ........................   Passed    0.53 sec
    Start 2: fixed_run
2/2 MemCheck #2: fixed_run ........................   Passed    0.53 sec

100% tests passed, 0 tests failed out of 2

-- Processing memory checking output:
1/2 MemCheck: #1: buggy_run ........................   Defects: 1
...
Memory checking results:
Memory Leak - 1
```

Note that `buggy_run` shows `Passed` as a *test* (the executable ran to completion), but the memory-processing phase reports `Defects: 1` — the leak.

### Step 3 — Inspect the per-test log

```bash
cat build/Testing/Temporary/MemoryChecker.1.log
```

Each test's full valgrind output (HEAP SUMMARY, LEAK SUMMARY, ERROR SUMMARY) is written to `build/Testing/Temporary/MemoryChecker.<N>.log`, where `<N>` is the test number.

## Root cause

The caller owns the memory returned by `load_device_readings()`.

Because `main()` receives the allocated pointer, `main()` is responsible for freeing it when the data is no longer needed.

The buggy version forgets this step:

```c
DeviceReading *readings = load_device_readings(&reading_count);
print_device_readings(readings, reading_count);
// missing: free(readings);
```

## Run the fixed program with Valgrind

```bash
valgrind --leak-check=full --show-leak-kinds=all ./build/fixed
```

Expected result:

```text
All heap blocks were freed -- no leaks are possible
```

The fixed version releases the memory with `free(readings)` after the allocated data is no longer needed.

## Clean build files

```bash
rm -rf build
```

## Key lesson

A memory leak does not always crash the program immediately.

In long-running software — daemons, embedded services, IoT gateways, monitoring tools — repeated leaks can slowly consume memory and eventually destabilize the system.

Two workflows reach the same conclusion:

1. **Manual:** `valgrind --leak-check=full --show-leak-kinds=all ./build/buggy`, then look for `definitely lost`.
2. **Automated:** `ctest --test-dir build -T memcheck`, then read `MemoryChecker.<N>.log`.

Either way, the method is the same: find where the leaked memory was allocated, identify who owns it, and add the missing cleanup in the correct place.
