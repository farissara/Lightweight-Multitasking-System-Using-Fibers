#include <iostream>
#include "context.hpp"

// Global contexts for main and fibers
Context main_context, foo_context, goo_context;

// Fiber 1 function
void foo() {
    std::cout << "You called foo" << std::endl;
    set_context(&main_context);  // Return control to the main context
}

// Fiber 2 function
void goo() {
    std::cout << "You called goo" << std::endl;
    set_context(&main_context);  // Return control to the main context
}

int main() {
    // Allocate stacks for foo and goo
    char stack_foo[4096];
    char stack_goo[4096];

    // Setup stack pointers with proper alignment
    char *sp_foo = stack_foo + sizeof(stack_foo);
    sp_foo = reinterpret_cast<char *>((reinterpret_cast<uintptr_t>(sp_foo) & -16L));
    sp_foo -= 128;  // Account for Red Zone

    char *sp_goo = stack_goo + sizeof(stack_goo);
    sp_goo = reinterpret_cast<char *>((reinterpret_cast<uintptr_t>(sp_goo) & -16L));
    sp_goo -= 128;  // Account for Red Zone

    // Initialize contexts for foo and goo
    foo_context.rip = reinterpret_cast<void *>(&foo);
    foo_context.rsp = sp_foo;

    goo_context.rip = reinterpret_cast<void *>(&goo);
    goo_context.rsp = sp_goo;

    // Flag to track fiber execution state
    static int step = 0;

    // Save the main context and switch to foo
    if (get_context(&main_context) == 0) {
        if (step == 0) {
            std::cout << "Setting context for foo" << std::endl;
            step = 1;  // Update flag to prevent re-entering this block
            set_context(&foo_context);
        }
    }

    // Save the main context and switch to goo
    if (get_context(&main_context) == 0) {
        if (step == 1) {
            std::cout << "Setting context for goo" << std::endl;
            step = 2;  // Update flag to prevent re-entering this block
            set_context(&goo_context);
        }
    }

    // Final message after all fibers have executed
    if (step == 2) {
        std::cout << "Both fibers have completed." << std::endl;
    }

    return 0;
}
