# fmt-v5

V5 integration for fmt, a C++ formatting library.

## Usage

### `pixi.toml`

```toml
[dependencies]
fmt-v5 = "*"
```

### `CMakeLists.txt`

```cmake
find_package(v5-platform REQUIRED)
find_package(fmt REQUIRED)
v5_program(Robot SOURCES src PLATFORM v5::platform LIBRARIES fmt::fmt-header-only)
```

## Upstream

[fmt](https://github.com/fmtlib/fmt)

## Changes

The [patch](https://github.com/RaidZeroLib/third-party/blob/main/packages/fmt-v5/header-only.patch) exports only `fmt::fmt-header-only` and marks the CMake package as architecture independent.
This lets the host and V5 compilers build fmt from the same headers.

It also corrects `FMT_VERSION` because the 10.1.1 archive reports 10.1.0, which breaks exact version checks in CMake.
