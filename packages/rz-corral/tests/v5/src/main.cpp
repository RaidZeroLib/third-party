#include "main.h"

#include "corral/corral.h"

#include <string_view>

#define STRING(x) #x
#define EXPANDED_STRING(x) STRING(x)
static_assert(std::string_view(EXPANDED_STRING(CORRAL_THREAD_LOCAL)) == "static");

corral::Task<int> answer() {
    co_return 42;
}

void opcontrol() {
    [[maybe_unused]] auto task = answer;
}
