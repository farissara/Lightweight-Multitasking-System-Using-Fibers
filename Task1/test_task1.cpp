#include "simpletest.h"
#include "context.hpp"
#include <iostream>

// Define global contexts
Context main_context = {};
Context foo_context = {};
Context goo_context = {};

char foo_stack[4096];
char goo_stack[4096];
void foo() {
    std::cout << "Test: Executing foo()" << std::endl;
    swap_context(&foo_context, &main_context); // Return to main context
}

void goo() {
    std::cout << "Test: Executing goo()" << std::endl;
    swap_context(&goo_context, &main_context); // Return to main context
}

// Test Fixture for Task 1
DEFINE_TEST(Task1_ContextSwitching) {
    // Initialize foo_context and goo_context
    foo_context.rip = reinterpret_cast<void *>(&foo);
    foo_context.rsp = foo_stack + sizeof(foo_stack); // Set to top of stack
    foo_context.rsp = reinterpret_cast<void *>((reinterpret_cast<uintptr_t>(foo_context.rsp) & -16L)); // Align to 16 bytes

    goo_context.rip = reinterpret_cast<void *>(&goo);
    goo_context.rsp = goo_stack + sizeof(goo_stack); // Set to top of stack
    goo_context.rsp = reinterpret_cast<void *>((reinterpret_cast<uintptr_t>(goo_context.rsp) & -16L)); // Align to 16 bytes

    // Simulate context switching to foo
    std::cout << "Before switching to foo" << std::endl;
    swap_context(&main_context, &foo_context);
    std::cout << "Back in main context after foo" << std::endl;

    // Simulate context switching to goo
    std::cout << "Before switching to goo" << std::endl;
    swap_context(&main_context, &goo_context);
    std::cout << "Back in main context after goo" << std::endl;

    // Verify both fibers have completed
    std::cout << "Test: Both fibers have completed." << std::endl;
}

// Main function to execute all tests
int main() {
    bool result = TestFixture::ExecuteAllTests();
    return result ? 0 : 1;
}