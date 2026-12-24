if(TARGET v5gdb::v5gdb)
    return()
endif()

include(CMakeFindDependencyMacro)
find_dependency(pros)

add_library(v5gdb::v5gdb STATIC IMPORTED)
set_target_properties(v5gdb::v5gdb PROPERTIES
    IMPORTED_LOCATION "${CMAKE_CURRENT_LIST_DIR}/libv5gdb.a"
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_LIST_DIR}/../../include"
    INTERFACE_LINK_LIBRARIES pros::kernel
    INTERFACE_COMPILE_FEATURES cxx_std_23)
