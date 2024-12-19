#include <iostream>
#include "fiber.h"
#include "scheduler.h"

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

void fiber_func2() {
    std::cout << "Fiber 2 started" << std::endl;

    // Access shared data
    int *data = static_cast<int *>(Scheduler::instance().current_fiber()->get_shared_data());

    std::cout << "Fiber 2: Value = " << *data << std::endl;

    fiber_exit();  // Fiber 2 completes
}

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
