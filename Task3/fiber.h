#ifndef FIBER_H
#define FIBER_H

#include "context.hpp"
#include <cstdint>
class Fiber {
private:
    Context context_;
    char *stack_;
    void *shared_data_;

public:
    Fiber(void (*func)(), void *shared_data = nullptr) {
        stack_ = new char[4096];  // Allocate 4KB stack
        char *sp = stack_ + 4096;

        // Align stack pointer to 16 bytes and reserve Red Zone
        sp = reinterpret_cast<char *>((reinterpret_cast<uintptr_t>(sp) & -16L));
        sp -= 128;

        // Initialize fiber context
        context_.rip = reinterpret_cast<void *>(func);
        context_.rsp = sp;
        shared_data_ = shared_data;
    }

    ~Fiber() {
        delete[] stack_;
    }

    Context *get_context() {
        return &context_;
    }

    void *get_shared_data() {
        return shared_data_;
    }
};

#endif
