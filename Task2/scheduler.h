#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <deque>
#include "fiber.h"

class Scheduler {
private:
    Context scheduler_context_;
    std::deque<Fiber *> fibers_;
    Fiber *current_fiber_;

public:
    Scheduler() : current_fiber_(nullptr) {}

    void spawn(Fiber *fiber) {
        fibers_.push_back(fiber);
    }
    Context *get_scheduler_context() {
        return &scheduler_context_;
    }
    void run() {
        while (!fibers_.empty()) {
            current_fiber_ = fibers_.front();
            fibers_.pop_front();

            // Switch to the fiber's context
            swap_context(&scheduler_context_, current_fiber_->get_context());
        }
        current_fiber_ = nullptr;
    }

    void fiber_exit() {
        // Return control to the scheduler
        swap_context(current_fiber_->get_context(), &scheduler_context_);
    }

    Fiber *current_fiber() const {
        return current_fiber_;
    }

    static Scheduler &instance() {
        static Scheduler scheduler_instance;
        return scheduler_instance;
    }
};

// Global API functions
inline void spawn(Fiber *fiber) {
    Scheduler::instance().spawn(fiber);
}

inline void run_scheduler() {
    Scheduler::instance().run();
}

inline void fiber_exit() {
    Scheduler::instance().fiber_exit();
}

#endif
