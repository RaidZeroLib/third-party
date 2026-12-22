#ifdef CORRAL_THREAD_LOCAL
#error "Host builds should use corral's default thread-local storage"
#endif

#include "corral/corral.h"

corral::Task<int> answer() {
    co_return 42;
}

corral::Task<int> both() {
    auto [a, b] = co_await corral::allOf(answer(), answer());
    co_return a + b;
}

int main() {
    // Only compiled: running tasks needs an event loop
    [[maybe_unused]] auto task = both;
    return 0;
}
