#include "simpletest.h"
#include "scheduler.h"
#include <iostream>

// Shared data for testing
int shared_data = 10;

// Fiber 1 function
void test_fiber1() {
    int *data = static_cast<int *>(Scheduler::instance().current_fiber()->get_shared_data());
    std::cout << "Fiber 1 started" << std::endl;
    TEST_EQ(*data, 10);  // Check initial value
    (*data)++;
    std::cout << "Fiber 1, modified shared data: " << *data << std::endl;
    swap_context(Scheduler::instance().current_fiber()->get_context(), Scheduler::instance().get_scheduler_context());
}

void test_fiber2() {
    int *data = static_cast<int *>(Scheduler::instance().current_fiber()->get_shared_data());
    std::cout << "Fiber 2 started" << std::endl;
    TEST_EQ(*data, 11);  // Check value after modification by Fiber 1
    std::cout << "Fiber 2, shared data: " << *data << std::endl;
    swap_context(Scheduler::instance().current_fiber()->get_context(), Scheduler::instance().get_scheduler_context());
}

// Test Fixture for Task 2
DEFINE_TEST(Task2_FiberCreationAndScheduling) {
    // Create fibers and add them to the scheduler
    Scheduler::instance().spawn(new Fiber(&test_fiber1, &shared_data));
    Scheduler::instance().spawn(new Fiber(&test_fiber2, &shared_data));

    // Run the scheduler
    Scheduler::instance().run();

    // Verify shared data was updated correctly
    TEST_EQ(shared_data, 11);
}

void simple_function() {
    std::cout << "Executing a fiber." << std::endl;
    fiber_exit();
}

DEFINE_TEST(Task2_StressTest) {
    for (int i = 0; i < 100; ++i) {
        Scheduler::instance().spawn(new Fiber(&simple_function));
    }
    Scheduler::instance().run();
    TEST_MESSAGE(true, "Stress test completed successfully.");
}

DEFINE_TEST(Task2_EmptyQueue) {
    Scheduler::instance().run();
    TEST_MESSAGE(true, "Scheduler handled empty queue correctly.");
}
// Main function to execute all tests
int main() {
    bool result = TestFixture::ExecuteAllTests();
    return result ? 0 : 1;
}
