# Assignment-2-Synchronization-and-Processes

This repository contains my solution for Assignment 2 – Synchronization and Processes in the Operating Systems course. The assignment is based on the xv6-riscv teaching operating system.

xv6 (RISC-V) -- Synchronization Mechanisms
Implementation of synchronization primitives and multi-process coordination mechanisms in xv6-riscv.

Overview
This project extends xv6 with:

A kernel-level Peterson lock for mutual exclusion between two processes
A userspace tournament tree for synchronization across multiple processes
Custom system calls for lock management
Efficient CPU usage using yield instead of busy waiting

All tasks were implemented in a single xv6 copy without breaking existing functionality.

Implemented Features

1. Peterson Lock (Kernel)

System calls:

int peterson_create(void);
int peterson_acquire(int lock_id, int role);
int peterson_release(int lock_id, int role);
int peterson_destroy(int lock_id);

Features:
- Mutual exclusion between two processes
- Uses atomic operations (__sync primitives)
- Avoids busy waiting using yield()
- Global lock table in kernel (supports multiple locks)

2. Tournament Tree (Userspace)

Library functions:

int tournament_create(int processes);
int tournament_acquire(void);
int tournament_release(void);

Features:
- Supports up to 16 processes (power of 2)
- Built using Peterson locks
- Binary tree structure for scalable locking
- Each process follows a path from leaf to root
- Locks acquired top-down and released bottom-up

3. Tournament Program

tournament.c:
- Creates multiple processes
- Each process acquires the root lock
- Prints its PID and tournament ID
- Ensures no overlapping critical sections

Build & Run

make clean
make qemu

Inside xv6:

tournament 8
tournament 16

Exit QEMU:

Ctrl + A, then X

Environment

xv6-riscv
QEMU
Docker Dev Container
VS Code

Notes

- Focus on synchronization and mutual exclusion
- Demonstrates transition from theory (Peterson) to practical OS implementation
- Designed to work correctly under concurrent execution
