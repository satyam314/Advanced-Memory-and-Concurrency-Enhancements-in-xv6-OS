# Advanced Memory and Concurrency Enhancements in xv6

A collection of operating-system projects and experiments extending **MIT's xv6** with mechanisms for process management, inter-process communication, shared memory, synchronization, threading, and shell implementation.

The repository explores OS concepts by modifying and extending xv6 at both the **kernel and user level**, alongside standalone implementations of concurrency primitives and synchronization problems.

## Overview

[xv6](https://github.com/mit-pdos/xv6-public) is a teaching operating system inspired by Unix Version 6 and implemented for a modern multiprocessor environment. This project builds on xv6 to explore core operating-system mechanisms including **processes, memory management, inter-process communication, concurrency, synchronization, and system programming**.

The repository contains implementations and experiments covering:

* Process creation and management
* System-call interaction
* Inter-process communication (IPC)
* Shared memory
* Producer-consumer synchronization
* POSIX-style IPC mechanisms
* Multithreading
* Reader-writer locks
* Semaphores / zemaphores
* Master-worker concurrency
* Custom shell implementation
* Process-related xv6 modifications
* OS laboratory and quiz exercises

## Repository Structure

```text
.
├── intro-code/
│   └── Introductory xv6 exercises
│
├── xv6-proc-code/
│   ├── xv6-proc-code/
│   ├── xv6-public-patch/
│   └── testcases/
│
├── ipc-code/
│   ├── client/
│   ├── cons/
│   ├── prod/
│   ├── war/
│   ├── shared-memory programs
│   └── socket-based IPC programs
│
├── pthreads-sync-code/
│   ├── master-worker/
│   ├── rwlock/
│   ├── zemaphore/
│   └── synchronization exercises
│
├── shell-code/
│   ├── my_shell.c
│   ├── shell
│   └── shell programming exercises
│
├── threadsandSync/
│   └── threading and synchronization work
│
└── labquiz4_code/
    ├── q1-xv6/
    ├── q2-xv6/
    └── q3-xv6/
```

The directory structure is based on the current repository contents.

## Key Components

### 1. xv6 Process Management

The `xv6-proc-code` directory contains modifications to xv6 focused on process-related functionality, together with a patched xv6 tree and test cases.

This part of the project provides hands-on experience with:

* Process lifecycle
* Kernel data structures
* System calls
* Process creation and termination
* User-kernel interaction
* xv6 kernel modifications
* Kernel-level testing

```text
User Program
     │
     ▼
 System Call
     │
     ▼
 xv6 Kernel
     │
     ▼
 Process Management
```

### 2. Inter-Process Communication

The `ipc-code` directory explores multiple IPC mechanisms and synchronization patterns.

It contains implementations involving:

* Client-server communication
* Producer-consumer communication
* Shared memory
* POSIX-style shared-memory examples
* Socket-based communication
* Concurrent producer/consumer workloads

The repository also contains original and modified versions of shared-memory producer/consumer and socket client/server programs, making the directory useful for comparing different IPC approaches.

### 3. Pthreads and Synchronization

The `pthreads-sync-code` directory focuses on synchronization primitives and concurrent programming.

It includes implementations and exercises involving:

#### Reader-Writer Locks

Allows multiple concurrent readers while ensuring exclusive access for writers.

```text
          ┌── Reader
          │
Shared ───┼── Reader
Resource  │
          └── Writer
```

The implementation demonstrates the challenges of coordinating concurrent access while maintaining correctness.

#### Zemaphore

A semaphore-style synchronization abstraction used to coordinate concurrent threads and control access to shared resources.

#### Master-Worker Model

A master thread distributes work among worker threads, providing an example of task parallelism and coordinated thread execution.

The repository currently contains these three dedicated synchronization areas under `pthreads-sync-code`.

### 4. Custom Shell

The `shell-code` directory contains a custom shell implementation along with several shell/process programming exercises.

The work explores:

* Command parsing
* Process creation
* Parent-child relationships
* Command execution
* Process synchronization
* Shell interaction with the operating system

The directory includes `my_shell.c`, a compiled shell executable, and several process-oriented C programs.

### 5. Threading and Synchronization Experiments

The `threadsandSync` directory contains additional work related to multithreading and synchronization.

These experiments complement the pthread synchronization implementations and provide practical exposure to:

* Thread creation
* Shared state
* Synchronization
* Race conditions
* Concurrent execution

## Concepts Covered

| Area               | Concepts                                              |
| ------------------ | ----------------------------------------------------- |
| Processes          | `fork`, process lifecycle, parent-child relationships |
| Memory             | Address spaces, shared memory, memory isolation       |
| IPC                | Shared memory, sockets, client-server communication   |
| Concurrency        | Threads, parallel execution, race conditions          |
| Synchronization    | Locks, semaphores, reader-writer synchronization      |
| Scheduling         | Process/thread coordination                           |
| System Programming | System calls, process control, kernel interaction     |
| Shells             | Command parsing, process creation, execution          |
| OS Internals       | xv6 kernel modification and testing                   |

## Technologies

* **C**
* **C++**
* **xv6**
* **POSIX Threads (pthreads)**
* **Linux/Unix system calls**
* **QEMU**
* **Make**
* **Git**

## Running xv6

The original xv6 x86 implementation can be built and run using a suitable x86 toolchain and QEMU. The MIT xv6 repository provides the original source and build configuration.

A typical workflow is:

```bash
git clone <repository-url>
cd <xv6-directory>

make
make qemu
```

For xv6-based components in this repository, use the corresponding directory and follow its build configuration.

## Running the Pthread Programs

For standalone pthread programs, compile using GCC with pthread support:

```bash
gcc program.c -o program -pthread
```

Then run:

```bash
./program
```

For C++ programs:

```bash
g++ program.cpp -o program -pthread
./program
```

## Learning Objectives

This project provides practical experience with operating-system implementation and concurrent programming, particularly:

* Understanding how processes interact with the kernel
* Working with system calls and kernel data structures
* Implementing and using IPC mechanisms
* Managing shared state between concurrent execution contexts
* Identifying and preventing race conditions
* Designing synchronization primitives
* Understanding reader-writer synchronization
* Building multithreaded applications
* Implementing process-oriented shell functionality
* Modifying and testing a teaching operating system

## Acknowledgements

This project is based on **xv6**, the teaching operating system developed at MIT. xv6 is a reimplementation of Unix Version 6 intended to provide a simple and understandable environment for studying operating-system concepts.

For more information about xv6, see the official MIT repository:

https://github.com/mit-pdos/xv6-public

## Author

**Satyam**

This repository was developed as part of operating-system coursework and laboratory work, with a focus on **memory management, processes, inter-process communication, concurrency, and synchronization**.
