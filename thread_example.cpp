#include "thread_utils.h"

#include <iostream>
#include <thread>

static auto dummyFunction(int a, int b, bool sleep) {
    std::cout << "dummyFunction(" << a << "," << b << ")" << '\n';
    std::cout << "dummyFunction output=" << a + b << '\n';

    if (sleep) {
        std::cout << "dummyFunction sleeping..." << '\n';

        using namespace std::literals::chrono_literals;
        std::this_thread::sleep_for(5s);
    }

    std::cout << "dummyFunction done." << '\n';
}

int main(int /*unused*/, char** /*unused*/) {
    using namespace Common;

    auto t1 = createAndStartThread(-1, "dummyFunction1", dummyFunction, 12, 21, false);
    auto t2 = createAndStartThread(1, "dummyFunction2", dummyFunction, 15, 51, true);

    std::cout << "main waiting for threads to be done." << '\n';
    if (t1)
        t1->join();
    if (t2)
        t2->join();
    std::cout << "main exiting." << '\n';

    return 0;
}