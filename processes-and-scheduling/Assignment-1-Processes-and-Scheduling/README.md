# Operating Systems -- Assignment 1- Processes-and-Scheduling
This repository contains my solution for Assignment 1 – Processes and Scheduling in the Operating Systems course.  The assignment is based on the xv6-riscv teaching operating system

### xv6 (RISC-V) -- Processes and System Calls

Implementation of custom system calls and process management features in
xv6-riscv as part of an Operating Systems course assignment.

------------------------------------------------------------------------

## Overview

This project extends the xv6 teaching operating system with:

-   A basic userspace program
-   A new system call (`memsize`)
-   Extended `exit` and `wait` functionality with exit messages
-   Multi-process creation (`forkn`) and synchronization (`waitall`)
-   Parallel array processing using multiple processes

All tasks were implemented in a single xv6 copy without breaking
existing functionality.

------------------------------------------------------------------------

## Implemented Features

### 1. Hello World

-   Added `helloworld.c`
-   Prints: `Hello World xv6`

------------------------------------------------------------------------

### 2. `memsize` System Call

``` c
int memsize(void);
```

Returns the size (in bytes) of the calling process's memory.

Includes: - Kernel implementation - Userspace wrapper - Test program:
`memsize_test.c`

------------------------------------------------------------------------

### 3. Exit Message Support

Extended:

``` c
exit(char *msg);
wait(int *status, char *msg);
```

-   Added `exit_msg` field to PCB
-   Parent receives child exit message
-   Modified shell to print exit messages

Test program: `goodbye.c`

------------------------------------------------------------------------

### 4. `forkn` and `waitall`

#### `forkn`

``` c
int forkn(int n, int* pids);
```

-   Creates up to 16 child processes
-   Cleans up on partial failure
-   Parent returns 0, children return index (1..n)

#### `waitall`

``` c
int waitall(int* n, int* statuses);
```

-   Waits for all child processes
-   Returns number of children and their exit statuses

------------------------------------------------------------------------

### Parallel Computation -- `bigarray.c`

-   Initializes array of size 2¹⁶
-   Distributes work across 4 child processes
-   Each child computes partial sum
-   Parent collects results and prints total

Expected final sum:

2147450880

------------------------------------------------------------------------

## Build & Run

``` bash
make clean
make qemu
```

Inside xv6:

    helloworld
    memsize_test
    goodbye
    bigarray

Exit QEMU:

    Ctrl + A, then X

------------------------------------------------------------------------

## Environment

-   xv6-riscv
-   QEMU
-   Docker Dev Container
-   VS Code
