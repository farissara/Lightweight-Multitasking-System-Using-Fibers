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
5. [Task 2: Fiber Class and Scheduler](#task-2-fiber-class-and-scheduler)
   - [Project Structure](#project-structure-1)
   - [Features](#features-2)
   - [Code Examples](#code-examples-1)
   - [How it Works](#how-it-works-1)
   - [Example Output](#example-output-1)
   - [Testing](#testing)
6. [Task 3: Yield Functionality ](#task-3-yield-functionality)
   - [Project Structure](#project-structure-2)
   - [Features](#features-3)
   - [Code Examples](#code-examples-2)
   - [How it Works](#how-it-works-2)
   - [Example Output](#example-output-2)
   - [Testing](#testing-1)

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
- Fibers are managed using **std::** .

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
     - For Testing:
         ```bash
         g++ -std=c++11 -o test_task1 test_task1.cpp simpletest.o context.s
         ```
   - For Task 2:
     ```bash
     g++ -std=c++11 -o task2 main.cpp context.s
     ```
      - For Testing:
         ```bash
         g++ -std=c++11 -o test_task2 test_task2.cpp simpletest.o context.s
         ```
   - For Task 3:
     ```bash
      g++ -std=c++11 -o task3 main.cpp context.s
     ```
      - For Testing:
         ```bash
         g++ -std=c++11 -o test_task3 test_task3.cpp simpletest.o context.s
         ```
3. Run the files:
    - For Task 1:
      ```bash
      ./task1
      ```
      - For Testing:
         ```bash
         ./test_task1
         ```
    - For Task 2:
      ```bash
      ./task2 
      ```
      - For Testing:
         ```bash
         ./test_task2
         ```
    - For Task 3:
      ```bash
         ./task3
      ```
      - For Testing:
         ```bash
         ./test_task3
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

## Task 2: Fiber Class and Scheduler 

Task 2 introduces:
1. A **Fiber** class to encapsulate stack and context management.
2. A **Scheduler** class to manage and execute fibers in **round-robin order.**

### Project Structure

The project is organized as follows:

```plaintext
project/
│-- context.hpp        # Context structure and API declarations
│-- context.s          # Assembly implementation of context switching
│-- main.cpp           # Task 2: Fiber class and scheduler
│-- fiber.hpp          # Fiber class definition 
│-- scheduler.hpp      # Scheduler class for managing fibers
|-- test_task2.cpp     # Testing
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
    current_fiber_ = nullptr;
}
```
#### Shared Data
Fibers access shared data passed during creation:
```c++
int *data = static_cast<int *>(Scheduler::instance().current_fiber()->get_shared_data());
```
### How it Works

- Two fibers (`foo` and `goo`) are created and added to the scheduler.
- The scheduler executes fibers one by one in round-robin order.
- Each fiber prints its state and interacts with shared data.


### Example Output

![alt text](Task2.png)
---

### Testing 

For Task 2, the tests focus on verifying the functionality of the Fiber class and the Scheduler class. The goal is to ensure that the scheduler can manage multiple fibers, execute them in a round-robin fashion, and handle various scenarios such as an empty queue and large numbers of fibers.

#### Code Examples
##### Empty Scheduler Queue
This test ensures that the scheduler can handle an empty queue without crashing. It verifies that the scheduler correctly identifies that there are no fibers to run and exits gracefully.

```c
DEFINE_TEST(Task2_EmptyQueue) {
    Scheduler::instance().run();
    TEST_MESSAGE(true, "Scheduler handled empty queue correctly.");
}
```
##### Stress Test with Large Number of Fibers
```c
DEFINE_TEST(Task2_StressTest) {
    for (int i = 0; i < 1000; ++i) {
        Scheduler::instance().spawn(new Fiber(&simple_function));
    }
    Scheduler::instance().run();
    TEST_MESSAGE(true, "Stress test completed successfully.");
}
```
##### Example Output

![alt text](Test2.png)
![alt text](Testt2.png)
---
## Task 3: Yield Functionality  

Task 3 adds the ability for fibers to **pause execution** using `yield` and resume later. This demonstrates cooperative multitasking.
### Project Structure

The project is organized as follows:

```plaintext
project/
│-- context.hpp       
│-- context.s          
│- main.cpp          
│-- fiber.h         
│-- scheduler.h
|-- test_task3.cpp         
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
```c++ 
inline void yield() {
    Scheduler::instance().yield();
}
```
#### Fiber Function with Yield
Fiber 1 yields after modifying shared data:
```c++
void fiber_func1() {
    std::cout << "Fiber 1 started" << std::endl;

    // Access shared data
    int *data = static_cast<int *>(Scheduler::instance().current_fiber()->get_shared_data());

    std::cout << "Fiber 1: Value before yield = " << *data << std::endl;
    (*data)++;  // Increment shared data

    yield();  // Yield control back to the scheduler

    std::cout << "Fiber 1 resumed: Value = " << *data << std::endl;
    fiber_exit();  // Fiber 1 completes
}
```
```c++
void fiber_func2() {
    std::cout << "Fiber 2 started" << std::endl;

    // Access shared data
    int *data = static_cast<int *>(Scheduler::instance().current_fiber()->get_shared_data());

    std::cout << "Fiber 2: Value = " << *data << std::endl;

    fiber_exit();  // Fiber 2 completes
}
```
```c++
int main() {
    std::cout << "Entered main" << std::endl;

    int shared_data = 10;  // Shared data between fibers

    // Create fibers
    Fiber *fiber1 = new Fiber(&fiber_func1, &shared_data);
    Fiber *fiber2 = new Fiber(&fiber_func2, &shared_data);

    // Add fibers to the scheduler
    spawn(fiber1);
    spawn(fiber2);

    // Run the scheduler
    run_scheduler();

    std::cout << "All fibers completed" << std::endl;

    return 0;
}
```
### How it Works

- **Fiber 1** starts execution, modifies shared data, and calls yield to pause.
- The scheduler resumes **Fiber 2**, which prints the shared data.
- The scheduler then resumes **Fiber 1**, which continues execution from where it paused.



### Example Output

![alt text](Task3.png)
---

### Testing 

For Task 3, the tests focus on verifying the yield functionality. The goal is to ensure that fibers can pause execution using yield and resume from the exact point they left off. The tests cover various scenarios, including nested yield calls, frequent yields, and shared data modification across multiple yields.

#### Code Examples
##### Nested Yield Calls

```c
DEFINE_TEST(Task3_NestedYield) {
    Scheduler::instance().spawn(new Fiber(&nested_yield_fiber));
    Scheduler::instance().run();
    TEST_MESSAGE(true, "Nested yield test passed.");
}
```
##### Frequent Yields
This test creates a fiber that calls yield frequently to verify that the scheduler can handle frequent context switches efficiently.

```c
DEFINE_TEST(Task3_FrequentYield) {
    Scheduler::instance().spawn(new Fiber(&frequent_yield_fiber));
    Scheduler::instance().run();
    TEST_MESSAGE(true, "Frequent yield test completed successfully.");
}
```

##### Shared Data Modification with Yield
This test verifies that fibers can correctly modify shared data across multiple yields. It ensures that the scheduler maintains the correct state of shared data and that fibers can safely interact with it.

```c
DEFINE_TEST(Task3_SharedData) {
    shared_data = 1;
    Scheduler::instance().spawn(new Fiber(&test_fiber1, &shared_data));
    Scheduler::instance().spawn(new Fiber(&test_fiber3, &shared_data));

    Scheduler::instance().run();

    // Expected shared_data = ((1 + 1 + 1) * 2) = 6
    TEST_EQ(shared_data, 6);
}
```
##### Example Output

![alt text](Test3.png)

---