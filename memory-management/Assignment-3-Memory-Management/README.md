# Assignment-3-Memory-Management

This repository contains my solution for Assignment 3 – Memory Management in the Operating Systems course. The assignment is based on the xv6-riscv teaching operating system.

xv6 (RISC-V) -- Shared Memory and Multi-Process Logging
Implementation of shared memory mechanisms and concurrent logging between multiple processes in xv6-riscv.

Overview
This project extends the xv6 teaching operating system with:

Shared memory support between processes
New system calls for mapping and unmapping shared pages
Safe memory management with shared page tracking
A multi-process logging system using a shared buffer
Atomic operations for synchronization between processes

All tasks were implemented in a single xv6 copy without breaking existing functionality.

Implemented Features

1. Shared Memory (Kernel)

Core functions:

uint64 map_shared_pages(struct proc* src_proc,
                       struct proc* dst_proc,
                       uint64 src_va,
                       uint64 size);

uint64 unmap_shared_pages(struct proc* p,
                         uint64 addr,
                         uint64 size);

Features:
- Maps physical pages from one process to another
- Supports non page-aligned addresses
- Maintains correct process memory size (sz)
- Introduces PTE_S flag to mark shared pages
- Prevents double-free of physical memory
- Extends uvmunmap() to handle shared pages safely

System calls:
- sys_map_shared_pages
- sys_unmap_shared_pages

Test program: shmem_test.c
- Shares memory between parent and child
- Verifies read/write across processes
- Tests mapping, unmapping, and malloc behavior
- Validates correct memory size tracking

---

2. Multi-Process Logging System

log_test.c:

- Uses shared memory buffer between processes
- Multiple child processes write messages concurrently
- Parent process reads and prints messages

Logging mechanism:
- Each message starts with a 32-bit header:
  - 16 bits: child index
  - 16 bits: message length
- Uses __sync_val_compare_and_swap for atomic header writes
- Prevents overlapping writes between processes
- Ensures proper memory alignment (4-byte aligned)

Features:
- Safe concurrent writes to shared buffer
- Variable-length message support
- Handles buffer boundaries safely
- Demonstrates synchronization without locks

---

Build & Run

make clean
make qemu

Inside xv6:

shmem_test
log_test

Exit QEMU:

Ctrl + A, then X

---

Environment

xv6-riscv
QEMU
Docker Dev Container
VS Code

---

Notes

- Focus on virtual memory and process interaction
- Demonstrates practical use of page tables and memory mapping
- Highlights challenges of shared memory and concurrency
- Uses atomic operations instead of traditional locks
