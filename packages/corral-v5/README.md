# corral-v5

V5 integration for corral, a C++20 library for structured concurrency.

## Usage

### `pixi.toml`

```toml
[dependencies]
corral-v5 = "*"
```

### `CMakeLists.txt`

```cmake
find_package(v5-platform REQUIRED)
find_package(corral REQUIRED)
v5_program(Robot SOURCES src PLATFORM v5::platform LIBRARIES corral::corral)
```

## Upstream

[corral](https://github.com/hudson-trading/corral)

## Changes

The [CMake patch](https://github.com/RaidZeroLib/third-party/blob/main/packages/corral-v5/v5-thread-local.patch) sets `CORRAL_THREAD_LOCAL=static` on V5 because the runtime may lack per-task C++ thread-local storage.
Host builds retain `thread_local`.
