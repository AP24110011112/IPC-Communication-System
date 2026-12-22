# IPC Communication System in C

A Linux-based academic project demonstrating **Inter-Process
Communication (IPC)** concepts using C.

## Overview

This project brings together multiple C programs related to process
communication and coordination. It is designed to help understand how
independent processes can exchange information and coordinate their work
in a Linux environment.

## Features

The repository contains separate source files for the following topics:

-   **Message Passing** --- a program focused on communication between
    processes through message passing.
-   **Message Queue** --- a program focused on queue-based inter-process
    communication.
-   **Shared Memory** --- a program focused on shared-memory
    communication.
-   **Synchronization** --- a program focused on coordinating concurrent
    processes.
-   **Process Management** --- a program focused on process-related
    operations.
-   **Performance** --- a program for the project's performance-related
    component.
-   **Main Program** --- the project's main C source file.

> Note: The descriptions above identify the topics represented by the
> source-file names. Refer to the source code and comments for the exact
> implementation details and supported options.

## Technologies

-   C
-   Linux
-   Ubuntu on Windows Subsystem for Linux (WSL)
-   GCC (GNU Compiler Collection)
-   Git and GitHub

## Repository Structure

``` text
IPC-Communication-System/
├── main.c
├── message_passing.c
├── message_queue.c
├── shared_memory.c
├── synchronization.c
├── process.c
├── performance.c
├── .gitignore
└── README.md
```

## Requirements

Make sure the following are available in your Ubuntu/Linux environment:

-   GCC compiler
-   Git
-   A terminal (Ubuntu, Linux, or WSL)

On Ubuntu or WSL, install GCC and build tools with:

``` bash
sudo apt update
sudo apt install build-essential
```

Check that GCC is installed:

``` bash
gcc --version
```

## Compile and Run

Open a terminal in the project directory:

``` bash
cd ~/IPC_Project
```

Compile an individual source file:

``` bash
gcc main.c -o main
```

Run it:

``` bash
./main
```

You can compile the other source files individually in the same way. For
example:

``` bash
gcc message_passing.c -o message_passing
./message_passing
```

``` bash
gcc message_queue.c -o message_queue
./message_queue
```

``` bash
gcc shared_memory.c -o shared_memory
./shared_memory
```

``` bash
gcc synchronization.c -o synchronization
./synchronization
```

``` bash
gcc process.c -o process
./process
```

``` bash
gcc performance.c -o performance
./performance
```

If a program uses additional libraries or requires specific compiler
flags, follow the instructions in that source file or your project
documentation.

## Learning Objectives

This project can be used to explore:

-   How processes are created and managed in Linux.
-   Different approaches to inter-process communication.
-   How shared data can be accessed by multiple processes.
-   Why synchronization is important when processes operate
    concurrently.
-   How to compile and execute C programs in a Linux environment.

## How to Use

1.  Clone this repository.
2.  Open the project directory in Ubuntu/Linux or WSL.
3.  Read the relevant `.c` file.
4.  Compile that source file with GCC.
5.  Run the generated executable and follow any prompts displayed by the
    program.

Clone the repository:

``` bash
git clone https://github.com/AP24110011112/IPC-Communication-System.git
cd IPC-Communication-System
```

## Author

**Vellanki Vishnu Vardhan**

-   GitHub: [AP24110011112](https://github.com/AP24110011112)

## License

No license has been specified for this repository yet. Unless a license
is added, the default copyright rules apply.
