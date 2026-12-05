# Lab 04 - Deadlock with GDB

## Objective

This lab introduces how to investigate a deadlock in a multithreaded program with GDB.

You will learn how to:

- recognize a program that is stuck instead of crashed
- inspect all threads in GDB
- inspect where each thread is blocked
- infer a lock-wait relationship from thread backtraces
- fix a deadlock by using a consistent lock order

## Bug description

The program simulates two workers processing device state:

- `device_worker` locks `device_mutex`, then waits for `network_mutex`
- `network_worker` locks `network_mutex`, then waits for `device_mutex`

Each thread holds one mutex while waiting for the mutex held by the other thread. The program can therefore wait forever.

Unlike a segmentation fault, a deadlocked program usually does not crash. It remains alive but makes no progress.

## Files

```text
buggy.cpp      - Program with an intentional deadlock
fixed.cpp      - Corrected version with a consistent lock order
CMakeLists.txt - Builds both versions with pthread support
```

## Build on Linux

```bash
cmake -B build
cmake --build build
```

This creates `build/buggy` and `build/fixed`.

> This lab is intended to run on Linux. The source uses POSIX threads and
> `pthread_barrier_t`; a build on macOS should not be treated as validation of this lab.

## Reproduce the deadlock

Run the buggy program with a timeout so the shell does not wait forever:

```bash
timeout 5 ./build/buggy
```

The output should stop after messages similar to:

```text
Device worker: locking device mutex...
Network worker: locking network mutex...
Device worker: locking network mutex...
Network worker: locking device mutex...
```

The program is still running, but neither worker can finish.

## Debug with GDB

Start the program under GDB:

```bash
gdb ./build/buggy
```

Inside GDB:

```gdb
run
```

The program will stop making progress. Press `Ctrl-C` in GDB to interrupt it.

List all threads:

```gdb
info threads
```

Inspect every thread's backtrace:

```gdb
thread apply all bt
```

The important evidence is that one worker is blocked while trying to acquire `network_mutex`, while the other is blocked while trying to acquire `device_mutex`.

You can inspect individual threads with:

```gdb
thread 2
bt

thread 3
bt
```

The exact thread numbers may differ. Use the numbers printed by `info threads`.

## Root cause

The two workers acquire the same resources in different orders:

```text
device_worker:  device_mutex  -> network_mutex
network_worker: network_mutex -> device_mutex
```

This creates a circular wait:

```text
device_worker  holds device_mutex  and waits for network_mutex
network_worker holds network_mutex and waits for device_mutex
```

The four conditions commonly associated with deadlock are present:

1. Mutual exclusion — a mutex can be held by only one thread.
2. Hold and wait — each thread holds one mutex while waiting for another.
3. No preemption — a mutex is not forcibly taken from its owner.
4. Circular wait — each thread waits for a mutex held by the other.

## Run the fixed program

```bash
./build/fixed
```

The fixed version makes every worker acquire the mutexes in the same order:

```text
device_mutex -> network_mutex
```

Because there is no circular wait, one worker can finish and release both mutexes before the other worker continues.

## Key lesson

A deadlock is a liveness failure: the program may remain alive, but useful work stops progressing.

A practical debugging workflow is:

1. Confirm that the program is stuck rather than crashed.
2. Interrupt the program in GDB.
3. List all threads with `info threads`.
4. Compare their call stacks with `thread apply all bt`.
5. Identify which locks each thread holds and waits for.
6. Remove the circular wait, usually by enforcing a global lock order.
