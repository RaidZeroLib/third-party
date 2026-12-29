if(NOT TARGET v5::platform)
    include(CMakeFindDependencyMacro)
    find_dependency(pros)
    add_library(v5::platform ALIAS pros::kernel)
endif()

set(V5_PLATFORM pros)
