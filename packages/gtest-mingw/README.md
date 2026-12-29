# gtest-mingw

GoogleTest and GoogleMock built with MinGW GCC for Windows host tests.

## Usage

### `pixi.toml`

```toml
[environments.host.dependencies]
v5-gtest = "*"  # Selects gtest-mingw on Windows.
```

### `CMakeLists.txt`

```cmake
find_package(GTest REQUIRED)
v5_test(Robot-test SOURCES test LIBRARIES GTest::gtest_main)
```

## Upstream

[GoogleTest](https://github.com/google/googletest)

## Changes

The Windows GoogleTest binaries from conda-forge use the MSVC C++ ABI, which is incompatible with MinGW.
This package builds GoogleTest and GoogleMock with MinGW GCC to match the ABI of `v5-host-gcc`.
