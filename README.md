# **Fiber Context Switching System in C++**

1. [Introduction](#introduction)
2. [Features](#features)
3. [Getting Started](#getting-started)
   - [Prerequisites](#prerequisites)
   - [Installation](#installation)
4. [Task 1: Basic Context Switching](#task-1-basic-context-switching)
   - [Project Structure](#project-structure)
   - [Features](#features-1)
   - [Code Examples](#code-examples)
   - [How it Works](#how-it-works)
   - [Example Output](#example-output)
5. [Task 2: Fiber Cass and Scheduler](#task-2-fiber-cass-and-scheduler)
   - [Project Structure](#project-structure-1)
   - [Features](#features-2)
   - [Code Examples](#code-examples-1)
   - [How it Works](#how-it-works-1)
   - [Example Output](#example-output-1)
6. [Task 3: Yield Functionality ](#task-3-yield-functionality)
   - [Project Structure](#project-structure-2)
   - [Features](#features-3)
   - [Code Examples](#code-examples-2)
   - [How it Works](#how-it-works-2)
   - [Example Output](#example-output-2)

--------------------

## Introduction 

This project demonstrates a **lightweight multitasking system** using **fibers** in C++. The implementation focuses on **context switching**, **stack management**, and **cooperative multitasking**. The project is divided into three tasks:

1. **Task 1**: Basic context switching.
2. **Task 2**: Fiber class and a round-robin scheduler.
3. **Task 3**: Yield functionality for pausing and resuming fibers.

---

## **Features**

### 1. Context Switching
- Save and restore program state (instruction pointer, stack pointer, preserved registers).
- Implemented using low-level assembly functions:
  - **`get_context`**: Save the current execution state.
  - **`set_context`**: Restore a previously saved execution state.
  - **`swap_context`**: Save and immediately switch to another context.

### 2. Stack Management
- Each fiber is provided with its own stack:
  - **4KB per stack**.
  - Aligned to **16 bytes** for compliance with **System V x86-64 ABI**.
  - Reserve the **Red Zone** (128 bytes below the stack pointer).

### 3. Round-Robin Scheduler
- A **Scheduler** class executes fibers in **first-in, first-out (FIFO)** order.
- Fibers are managed using **`std::deque`**.

### 4. Yield Functionality
- Fibers can **pause execution** voluntarily using a `yield` function.
- The scheduler resumes paused fibers at a later time.

### 5. Shared Data Between Fibers
- Fibers can access and modify shared data passed during their creation.
- Demonstrates simple communication between tasks.

---



## Getting Started 

### Prerequisites


To run this project, you need the following installed on your system:

- A C++ compiler (e.g., GCC, Clang)
- A terminal or command prompt for running the compiled program

### Installation


1. Clone the repository:
   ```bash
   git clone https://gitlab.uwe.ac.uk/f2-sara/assignment.git
   cd Task1/Task2/Task3
   ```
2. Compile the source files:
   - For Task 1:
     ```bash
     g++ -std=c++11 -o task1 main.cpp context.s
     ```
   - For Task 2:
     ```bash
     g++ -std=c++11 -o task2 main.cpp context.s
     ```
   - For Task 3:
     ```bash
      g++ -std=c++11 -o task3 main.cpp context.s
     ```
3. Run the files:
    - For Task 1:
     ```bash
     ./task1
     ```
    - For Task 2:
     ```bash
     ./task2 
     ```
    - For Task 3:
     ```bash
      ./task3
     ```
 
----

## Task 1: Basic Context Switching 

Task 1 demonstrates the basics of context switching between two fiber-like functions (foo and goo) and the main program. Each fiber has its own isolated stack.

### Project Structure

The project is organized as follows:

```plaintext
project/
│-- context.hpp        # Context structure and API declarations
│-- context.s          # Assembly implementation of context switching
│-- task1.cpp          # Task 1: Basic context switching
```
### Features

- Implements context switching using the provided low-level assembly API:
   - `get_context`: Save the current state of execution.
   -  `set_context`: Restore and resume execution from a saved state
- Two lightweight fiber-like functions (`foo` and `goo`) switch execution.
- Proper **stack alignment:**
   - Aligns stack pointers to 16 bytes
   -  Reserve the **Red Zone** (128 bytes) for function calls.
- Control is explicitly passed between fibers and the main program.

### Code Examples

#### Setting Up Contexts
Initialize the context with the function to execute and the stack pointer:
```c++
foo_context.rip = reinterpret_cast<void *>(&foo);
foo_context.rsp = sp_foo;
```

#### Switching Contexts
Save the main context and switch to the fiber:
```c++
if (get_context(&main_context) == 0) {
    set_context(&foo_context);
}
```

### How it Works

- The **main function** saves its state using `get_context`.
- Execution switches to `foo` using `set_context`.
- `foo` prints a message and return control to `main`.
- Main saves its state again and switches to `goo`.
- `goo` prints a message and control returns to `main`.
- Main prints "Both fibers have completed."


### Example Output

![alt text](Task1.png)
---

## Task 2: Fiber Cass and Scheduler 

Task 2 introduces:
1. A **Fiber** class to encapsulate stack and context management.
2. A **Scheduler** class to manage and execute fibers in **round-robin order.**

### Project Structure

The project is organized as follows:

```plaintext
project/
│-- context.hpp        # Context structure and API declarations
│-- context.s          # Assembly implementation of context switching
│-- main.cpp          # Task 2: Fiber class and scheduler
│-- fiber.hpp          # Fiber class definition 
│-- scheduler.hpp         # Scheduler class for managing fibers
```
### Features
- **Fiber Class**:
   - Encapsulates stack allocation, alignment, and context initialization.
   - Allows fibers to access shared data passed during their creation.
- **Round-Robin Scheduler**:
   - A **Scheduler** class manages multiple fibers using a **FIFO queue**.
   -  Supports spawning and running fibers in order.
- Two lightweight fiber-like functions (`foo` and `goo`) switch execution.
- **Shared Data**:
   - Fibers can interact with shared data passed during their creation.
   -  Reserve the **Red Zone** (128 bytes) for function calls.


### Code Examples

#### Fiber Class
The `Fiber` class allocates a stack, aligns it, and initializes the context:
```c++
Fiber(void (*func)(), void *shared_data = nullptr) {
    stack_ = new char[4096];
    char *sp = stack_ + 4096;
    sp = reinterpret_cast<char *>((reinterpret_cast<uintptr_t>(sp) & -16L)) - 128;
    context_.rip = reinterpret_cast<void *>(func);
    context_.rsp = sp;
    shared_data_ = shared_data;
}
```

#### Scheduler Class
The `Scheduler` runs fibers in FIFO order:
```c++
void run() {
    while (!fibers_.empty()) {
        current_fiber_ = fibers_.front();
        fibers_.pop_front();
        swap_context(&scheduler_context_, current_fiber_->get_context());
    }
}
```
#### Shared Data
Fibers access shared data passed during creation:
```c++
int *data = static_cast<int *>(Scheduler::instance().current_fiber()->get_shared_data());
```
### How it Works

- Two fibers (`fiber_func1` and `fiber_func2`) are created and added to the scheduler.
- The scheduler executes fibers one by one in round-robin order.
- Each fiber prints its state and interacts with shared data.


### Example Output

![alt text](Task2.png)
---


## Task 3: Yield Functionality  

Task 3 adds the ability for fibers to **pause execution** using `yield` and resume later. This demonstrates cooperative multitasking.
### Project Structure

The project is organized as follows:

```plaintext
project/
│-- context.hpp        # Context structure and API declarations
│-- context.s          # Assembly implementation of context switching
│-- task1.cpp          # Task 1: Basic context switching
```
### Features

- **Yield Function**:
   - Adds a `yield` function that allows fibers to **pause execution** and return control to the scheduler.
   -  The scheduler re-queues paused fibers and resumes them later.
- **Resumption of Execution**:.
   - Fibers resume execution exactly where they paused.
- **Shared Data Demonstration**:
   - Fibers interact with shared data, demonstrating updates before and after yielding.

### Code Examples

#### Yield Function
The `yield` function pauses execution and returns control to the scheduler:
```c++
void yield() {
    if (current_fiber_) {
        fibers_.push_back(current_fiber_);
        swap_context(current_fiber_->get_context(), &scheduler_context_);
    }
}
```

#### Fiber Function with Yield
Fiber 1 yields after modifying shared data:
```c++
void fiber_func1() {
    std::cout << "Fiber 1: Value before yield = " << *data << std::endl;
    (*data)++;
    yield();
    std::cout << "Fiber 1 resumed: Value = " << *data << std::endl;
    fiber_exit();
}
```

### How it Works

- **Fiber 1** starts execution, modifies shared data, and calls yield to pause.
- The scheduler resumes **Fiber 2**, which prints the shared data.
- The scheduler then resumes **Fiber 1**, which continues execution from where it paused.



### Example Output

![alt text](Task3.png)
---
