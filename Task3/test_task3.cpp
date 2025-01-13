#include "simpletest.h"
#include "scheduler.h"
#include <iostream>

// Shared data for testing
int shared_data = 0;

// Fiber 1: Yields multiple times
void test_fiber1() {
    for (int i = 0; i < 3; ++i) {
        std::cout << "Fiber 1 executing, shared data: " << shared_data << std::endl;
        shared_data += 1;
        Scheduler::instance().yield();  // Yield control to the scheduler
    }
    fiber_exit();  // Exit the fiber cleanly
}

// Fiber 2: Yields and modifies shared data
void test_fiber2() {
    for (int i = 0; i < 2; ++i) {
        std::cout << "Fiber 2 executing, shared data: " << shared_data << std::endl;
        shared_data += 2;
        Scheduler::instance().yield();  // Yield control to the scheduler
    }
    fiber_exit();  // Exit the fiber cleanly
}

// Fiber 3: Runs to completion without yielding
void test_fiber3() {
    std::cout << "Fiber 3 executing, shared data: " << shared_data << std::endl;
    shared_data *= 2;
    fiber_exit();  // Exit the fiber cleanly
}

// Test 1: Verify basic fiber creation and yielding
DEFINE_TEST(Task3_FiberYielding) {
    Scheduler::instance().spawn(new Fiber(&test_fiber1, &shared_data));
    Scheduler::instance().spawn(new Fiber(&test_fiber2, &shared_data));

    Scheduler::instance().run();

    // ✅ Updated expected value to 7
    TEST_EQ(shared_data, 7);
}

// Test 2: Scheduler handles an empty queue
DEFINE_TEST(Task3_EmptyScheduler) {
    Scheduler::instance().run();  // Should not crash
    TEST_MESSAGE(true, "Scheduler handled empty queue correctly.");
}

// Test 3: Verify shared data between fibers
DEFINE_TEST(Task3_SharedData) {
    shared_data = 1;
    Scheduler::instance().spawn(new Fiber(&test_fiber1, &shared_data));
    Scheduler::instance().spawn(new Fiber(&test_fiber3, &shared_data));

    Scheduler::instance().run();

    // Expected shared_data = ((1 + 1 + 1) * 2) = 6
    TEST_EQ(shared_data, 6);
}

void nested_yield_fiber() {
    yield();
    yield();
    fiber_exit();
}

DEFINE_TEST(Task3_NestedYield) {
    Scheduler::instance().spawn(new Fiber(&nested_yield_fiber));
    Scheduler::instance().run();
    TEST_MESSAGE(true, "Nested yield test passed.");
}

void frequent_yield_fiber() {
    for (int i = 0; i < 100; ++i) {
        yield();
    }
    fiber_exit();
}

DEFINE_TEST(Task3_FrequentYield) {
    Scheduler::instance().spawn(new Fiber(&frequent_yield_fiber));
    Scheduler::instance().run();
    TEST_MESSAGE(true, "Frequent yield test completed successfully.");
}

// Main function to execute all tests
int main() {
    bool result = TestFixture::ExecuteAllTests();
    return result ? 0 : 1;
}
