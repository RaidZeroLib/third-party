# Lets find_package(v5-platform) find PROS as v5::platform.
include(CMakeFindDependencyMacro)
find_dependency(pros)

set(V5_PLATFORM pros)
if(NOT TARGET v5::platform)
    add_library(v5::platform ALIAS pros::kernel)
endif()
