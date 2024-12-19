#include <iostream>
#include "fiber.h"
#include "scheduler.h"

// Fiber 1 function
void fiber_func1() {
    std::cout << "Fiber 1 started" << std::endl;

    // Access shared data
    int *data = static_cast<int *>(Scheduler::instance().current_fiber()->get_shared_data());
    std::cout << "Fiber 1, " << *data << std::endl;

    fiber_exit();  // Exit Fiber 1
}

// Fiber 2 function
void fiber_func2() {
    std::cout << "Fiber 2 started" << std::endl;

    // Access shared data
    int *data = static_cast<int *>(Scheduler::instance().current_fiber()->get_shared_data());
    std::cout << "Fiber 2, " << *data << std::endl;

    fiber_exit();  // Exit Fiber 2
}

int main() {
    std::cout << "Entered main" << std::endl;

    int shared_data = 10;  // Shared data between fibers

    // Create two fibers
    Fiber *fiber1 = new Fiber(&fiber_func1, &shared_data);
    Fiber *fiber2 = new Fiber(&fiber_func2, &shared_data);

    // Add fibers to the scheduler
    spawn(fiber1);
    std::cout << "After adding Fiber 1" << std::endl;

    spawn(fiber2);
    std::cout << "After adding Fiber 2" << std::endl;

    // Run the scheduler
    run_scheduler();

    std::cout << "All fibers completed" << std::endl;

    return 0;
}
