include_guard(DIRECTORY)

find_package(v5-cmake REQUIRED)

if(NOT V5_TOOLCHAIN)
    message(FATAL_ERROR "pros builds for V5 with its toolchain. Run "
        "v5-cmake configure in an environment with a V5 toolchain, or pass --toolchain to CMake.")
endif()

set(PROS_KERNEL_VERSION 4.2.3)
set(PROS_LVGL_VERSION 9.2.0)

if(DEFINED ENV{XDG_CACHE_HOME} AND NOT "$ENV{XDG_CACHE_HOME}" STREQUAL "")
    set(_cache "$ENV{XDG_CACHE_HOME}/v5")
elseif(CMAKE_HOST_WIN32)
    set(_cache "$ENV{LOCALAPPDATA}/v5")
elseif(CMAKE_HOST_APPLE)
    set(_cache "$ENV{HOME}/Library/Caches/v5")
else()
    set(_cache "$ENV{HOME}/.cache/v5")
endif()

# PROS templates contain VEX's SDK or have no license, so they are downloaded instead of packaged.
# Files are made read-only because editors open them when navigating into PROS headers.
function(_pros_fetch name url sha256 out_dir)
    set(dir "${_cache}/pros/${name}")
    file(LOCK "${dir}.lock")
    if(NOT EXISTS "${dir}")
        message(STATUS "Downloading PROS ${name}")
        file(DOWNLOAD "${url}" "${dir}.zip" EXPECTED_HASH SHA256=${sha256})
        file(ARCHIVE_EXTRACT INPUT "${dir}.zip" DESTINATION "${dir}.tmp")
        file(CHMOD_RECURSE "${dir}.tmp"
            FILE_PERMISSIONS OWNER_READ GROUP_READ WORLD_READ
            DIRECTORY_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)
        file(RENAME "${dir}.tmp" "${dir}")
        file(REMOVE "${dir}.zip")
    endif()
    file(LOCK "${dir}.lock" RELEASE)
    set(${out_dir} "${dir}" PARENT_SCOPE)
endfunction()

_pros_fetch(kernel@${PROS_KERNEL_VERSION}
    "https://github.com/purduesigbots/pros/releases/download/${PROS_KERNEL_VERSION}/kernel%40${PROS_KERNEL_VERSION}.zip"
    96e3615674598a2a7de2034b43cc0ecb12c6d0f5a005e2974993c271122470fa PROS_KERNEL_DIR)
_pros_fetch(liblvgl@${PROS_LVGL_VERSION}
    "https://pros.cs.purdue.edu/v5/_static/releases/liblvgl%40${PROS_LVGL_VERSION}.zip"
    28ff83a873460d1e211ddaab5b7743ec998d63908b23d4021676711f173d4303 PROS_LVGL_DIR)

set(_firmware "${PROS_KERNEL_DIR}/firmware")
add_library(pros::kernel INTERFACE IMPORTED)
v5_platform(pros::kernel PRECOMPILED_HEADERS "${PROS_KERNEL_DIR}/include/main.h")
target_include_directories(pros::kernel INTERFACE "${PROS_KERNEL_DIR}/include" "${PROS_LVGL_DIR}/include")
target_compile_definitions(pros::kernel INTERFACE
    _POSIX_THREADS _UNIX98_THREAD_MUTEX_ATTRIBUTES _POSIX_TIMERS _POSIX_MONOTONIC_CLOCK
    _PROS_INCLUDE_LIBLVGL_LLEMU_H _PROS_INCLUDE_LIBLVGL_LLEMU_HPP)

# Compile this into each program. Nothing calls it, so the linker would drop it from a library.
target_sources(pros::kernel INTERFACE
    "$<$<STREQUAL:$<TARGET_PROPERTY:TYPE>,EXECUTABLE>:${CMAKE_CURRENT_LIST_DIR}/raw_serial.cpp>")

# Keep the boot code first, then archives, then project objects. Align the data sections
# so small changes to one section don't shift every address that follows it.
set(_layout "${CMAKE_CURRENT_BINARY_DIR}/pros.ld")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_firmware}/v5-common.ld")
file(READ "${_firmware}/v5-common.ld" _script)
foreach(_section IN ITEMS .text .rodata .data .bss)
    string(REPLACE "*(${_section})" "*.a:*(${_section} SORT_BY_NAME(${_section}.*))\n   *(${_section})"
        _script "${_script}")
endforeach()
foreach(_section IN ITEMS .rodata .data ".bss (NOLOAD)")
    string(REPLACE "${_section} : {" "${_section} : ALIGN(8192) {" _script "${_script}")
endforeach()
# LVGL 9.2 gives its display buffers byte alignment. Place them first in the
# aligned BSS so LVGL can access them as 32-bit pixels.
string(REPLACE "__bss_start = .;" "__bss_start = .;
   *liblvgl.a:*(.bss.display_buffer_1)
   . = ALIGN(4);
   *liblvgl.a:*(.bss.display_buffer_2)" _script "${_script}")
file(CONFIGURE OUTPUT "${_layout}" CONTENT "${_script}" @ONLY)
set_property(TARGET pros::kernel APPEND PROPERTY INTERFACE_LINK_DEPENDS "${_firmware}/v5.ld" "${_layout}")

# PROS links its own libc and libm, so only libgcc and libstdc++ come from the toolchain
target_link_options(pros::kernel INTERFACE
    -nostdlib
    "LINKER:-T,${_firmware}/v5.ld,-T,${_layout}"
    "LINKER:--gc-sections,--no-warn-rwx-segments,--sort-section=alignment,--sort-common")
# Preserve the PROS link order because it determines which weak definition the linker selects.
# Set this group as the standard libraries so CMake places it at the end of each link line.
# This lets the linker resolve references to libc and libm from all preceding libraries.
# PROS declares weak LCD references. Load LVGL's definitions before section garbage collection.
set(_libraries "-Wl,--start-group \"${_firmware}/libc.a\" \
-Wl,--whole-archive \"${PROS_LVGL_DIR}/firmware/liblvgl.a\" -Wl,--no-whole-archive \
\"${_firmware}/libm.a\" \"${_firmware}/libpros.a\" -lgcc -lstdc++ -Wl,--end-group")
set(CMAKE_C_STANDARD_LIBRARIES "${_libraries}")
set(CMAKE_CXX_STANDARD_LIBRARIES "${_libraries}")
