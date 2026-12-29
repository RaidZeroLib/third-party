#include "main.h"

#include <string_view>

#include "corral/corral.h"

#define STRING(x) #x
#define EXPANDED_STRING(x) STRING(x)
static_assert(std::string_view(EXPANDED_STRING(CORRAL_THREAD_LOCAL)) == "static");

corral::Task<int> answer() { co_return 42; }

corral::Task<int> both() {
    auto [a, b] = co_await corral::allOf(answer(), answer());
    co_return a + b;
}

void opcontrol() { [[maybe_unused]] auto task = answer; }
