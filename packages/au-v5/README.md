# au-v5

V5 integration for Au, a C++ library for physical units.

## Usage

### `pixi.toml`

```toml
[dependencies]
au-v5 = "*"
```

### `CMakeLists.txt`

```cmake
find_package(v5-platform REQUIRED)
find_package(Au REQUIRED)
v5_program(Robot SOURCES src PLATFORM v5::platform LIBRARIES Au::au)
```

## Upstream

[Au](https://github.com/aurora-opensource/au)

## Changes

The [patch](https://github.com/RaidZeroLib/third-party/blob/main/packages/au-v5/arch-independent.patch) disables CMake's pointer-size check for Au's header-only package.
This lets the 32-bit V5 use headers packaged on a 64-bit host.
