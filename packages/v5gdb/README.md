# v5gdb

CMake integration for v5gdb for debugging PROS programs with GDB.

## Usage

### `pixi.toml`

```toml
[environments.pros.dependencies]
v5gdb = "*"
```

### `CMakeLists.txt`

```cmake
find_package(v5-platform REQUIRED)
find_package(v5gdb REQUIRED)
v5_program(Robot SOURCES src PLATFORM v5::platform LIBRARIES v5gdb::v5gdb)
```

## Upstream

[v5gdb](https://github.com/vexide/v5gdb)

## Changes

The [CMake target](https://github.com/RaidZeroLib/third-party/blob/main/packages/v5gdb/cmake/pros/v5gdb-config.cmake) links the prebuilt debugger library with PROS.
