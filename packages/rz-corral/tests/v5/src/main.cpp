#include "main.h"

#include "corral/corral.h"

corral::Task<int> answer() {
    co_return 42;
}

void opcontrol() {
    [[maybe_unused]] auto task = answer;
}
