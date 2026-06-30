#pragma once

#include <atomic>
#include <functional>
#include <iostream>
#include <memory>
#include <pthread.h>
#include <sched.h>
#include <string>
#include <sys/syscall.h>
#include <thread>
#include <unistd.h>
#include <utility>

namespace Common {
/// Set affinity for current thread to be pinned to the provided core_id.
inline auto setThreadCore(int core_id) {
    cpu_set_t cpuset;

    CPU_ZERO(&cpuset);
    CPU_SET(core_id, &cpuset);

    return (pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &cpuset) == 0);
}

/// Creates a thread instance, setes affinity on it, assigns it a name and
/// passes the function to be run on that thread as well as the arguments to the function.
template <typename T, typename... A>
std::unique_ptr<std::thread> createAndStartThread(int core_id, const std::string& name, T&& func,
                                                  A&&... args) {
    std::atomic<bool> running(false);
    std::atomic<bool> failed(false);

    auto t = std::make_unique<std::thread>([core_id, name, func = std::forward<T>(func),
                                            ... args = std::forward<A>(args), &running,
                                            &failed]() mutable {
        if (core_id >= 0 && !setThreadCore(core_id)) {
            std::cerr << "Failed to set core affinity for " << name << " " << pthread_self()
                      << " to " << core_id << '\n';
            failed.store(true, std::memory_order_release);
            return;
        }
        if (auto rc = pthread_setname_np(pthread_self(), name.substr(0, 15).c_str())) {
            std::cerr << "Failed to set thread name: " << rc << "\n";
        }
        std::cerr << "Set core affinity for " << name << " " << pthread_self() << " to " << core_id
                  << '\n';

        /// running indicates affinity has been configured
        running.store(true, std::memory_order_release);

        std::invoke(std::move(func), std::move(args)...);
    });

    while (!running.load(std::memory_order_acquire) && !failed.load(std::memory_order_acquire)) {
        std::this_thread::yield();
    }

    if (failed.load(std::memory_order_acquire)) {
        t->join();
        return nullptr;
    }

    return t;
}

}  // namespace Common
