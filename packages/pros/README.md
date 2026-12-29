# pros

CMake integration for the PROS kernel and LVGL on VEX V5.

## Usage

### `pixi.toml`

```toml
[environments.pros.dependencies]
pros = "*"
v5-gcc = "*"
```

### `CMakeLists.txt`

```cmake
find_package(v5-platform REQUIRED)  # v5::platform aliases pros::kernel
v5_program(Robot SOURCES src PLATFORM v5::platform)
```

## Upstream

- [PROS](https://github.com/purduesigbots/pros)
- [liblvgl](https://github.com/purduesigbots/liblvgl)

## Changes

### Installation

The [CMake integration](https://github.com/RaidZeroLib/third-party/blob/main/packages/pros/cmake/pros-config.cmake) exposes PROS and LVGL as `pros::kernel` and precompiles `main.h` for robot programs.
CMake caches each version of the PROS kernel and LVGL once per user so projects can share them.
Downloading the release archives directly avoids redistributing the VEX SDK in this package.
The package also installs matching PROS and LVGL sources for GDB.

### Monolithic build

PROS defaults to a cold image for libraries and a hot image for project code.
The CMake build links both into a single binary so `v5-patch` can compute upload patches against a previous build.

### Memory layout

The memory layout is modified to optimize differential upload.

- Library sections come before project sections so edits to project code leave library addresses stable.
- The linker sorts library subsections by name for a consistent layout.
- The linker aligns `.rodata`, `.data` and `.bss` to 8 KiB boundaries so small changes can fit without moving later sections.

### LVGL initialization

PROS provides a weak, empty `display_initialize()` for programs that omit LVGL.
When linking a single binary, the linker can keep that stub even with `liblvgl.a` present, leaving the screen blank.
The build wraps only `liblvgl.a` in `--whole-archive` and `--no-whole-archive` so LVGL's implementation overrides the stub.

### LVGL alignment

The display buffers in liblvgl 9.2 have only byte alignment.
If either buffer lands on a misaligned address, LVGL can trigger an assertion that hangs PROS before `initialize()` runs ([liblvgl #53](https://github.com/purduesigbots/liblvgl/issues/53)).
The linker places both buffers at the start of `.bss` on 4-byte boundaries to satisfy `LV_DRAW_BUF_ALIGN`.

### Raw serial

The [serial driver](https://github.com/RaidZeroLib/third-party/blob/main/packages/pros/src/raw_serial.cpp) replaces the default PROS serial daemon to support raw serial communication.

- COBS framing is disabled by default.
- Startup banner is skipped.
- `pR` commands in the serial input daemon are disabled.
