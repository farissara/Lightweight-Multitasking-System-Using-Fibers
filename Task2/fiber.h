#pragma once
#include "context.hpp"
#include <cstdint>  // For uintptr_t

class Fiber {
public:
    Fiber(void (*func)(), void *shared_data = nullptr) {
        // Allocate 4KB stack
        stack_ = new char[4096];
        char *sp = stack_ + 4096;  // Set the stack pointer to the top of the stack

        // Align the stack to 16 bytes (per ABI requirements)
        sp = reinterpret_cast<char *>((reinterpret_cast<uintptr_t>(sp) & -16L));
        sp -= 128;  // Reserve space for the Red Zone

        // Set up the fiber context
        context_.rip = reinterpret_cast<void *>(func);  // Function pointer
        context_.rsp = sp;  // Stack pointer
        shared_data_ = shared_data;
    }

    ~Fiber() {
        delete[] stack_;  // Free the stack memory
    }

    Context *get_context() { return &context_; }

    void *get_shared_data() { return shared_data_; }

private:
    char *stack_;  // Fiber stack
    Context context_;  // Fiber context
    void *shared_data_;  // Pointer to shared data
};
