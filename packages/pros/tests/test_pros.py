import os
import subprocess
import sys
from pathlib import Path
from typing import NamedTuple

import pytest
from v5_templates import Template, TemplateKind

PREFIX = Path(sys.prefix)


@pytest.fixture(scope="module")
def cache_home(tmp_path_factory: pytest.TempPathFactory) -> Path:
    return tmp_path_factory.mktemp("PROS cache ゆっくりしていってね！！！")


def build(kind: TemplateKind, name: str, cache_home: Path) -> Path:
    source = cache_home / name
    template = Template(kind, source, toolchain="v5-gcc", host_toolchain="v5-host-gcc", platform="pros")
    template.render_shared()
    template.render_platform()

    directory = source / "build"
    toolchain = PREFIX / "share/v5-toolchain" / f"{template.toolchain}.cmake"
    env = dict(os.environ, XDG_CACHE_HOME=str(cache_home))
    subprocess.run(
        ["cmake", "-S", source, "-B", directory, "-G", "Ninja", "--toolchain", toolchain],
        env=env,
        check=True,
    )
    subprocess.run(["cmake", "--build", directory], env=env, check=True)
    return directory / "programs"


@pytest.fixture(scope="module")
def robot(cache_home: Path) -> Path:
    return build(TemplateKind.PROJECT, "Robot", cache_home) / "Robot.elf"


@pytest.mark.parametrize("symbol", ["prvIdleTask", "display_initialize"], ids=["kernel", "lvgl"])
def test_gdb_finds_packaged_source(robot: Path, symbol: str) -> None:
    sources = PREFIX / "share/v5-sources/pros"
    output = subprocess.check_output(
        ["arm-none-eabi-gdb", "-batch", robot, f"--directory={sources}", "-ex", f"list {symbol}", "-ex", "info source"],
        text=True,
    )
    assert f"Located in {sources}{os.sep}" in output


# Depend on robot so CMake downloads the kernel first.
@pytest.fixture(scope="module")
def kernel(robot: Path, cache_home: Path) -> Path:
    return cache_home / "v5/pros" / f"kernel@{os.environ['PKG_VERSION']}"


def test_kernel_version_matches_package(kernel: Path) -> None:
    assert kernel.is_dir()


def test_kernel_has_serial_daemon(kernel: Path) -> None:
    assert b"Serial Daemon (PROS)" in (kernel / "firmware/libpros.a").read_bytes()


class Symbol(NamedTuple):
    kind: str
    address: int


@pytest.fixture(scope="module")
def robot_symbols(robot: Path) -> dict[str, Symbol]:
    output = subprocess.check_output(["arm-none-eabi-nm", "--defined-only", "-C", robot], text=True)
    result: dict[str, Symbol] = {}
    for line in output.splitlines():
        fields = line.split(maxsplit=2)
        if len(fields) != 3:
            continue
        address, kind, name = fields
        result[name] = Symbol(kind, int(address, 16))
    return result


def test_user_initialize_overrides_kernel_stub(robot_symbols: dict[str, Symbol]) -> None:
    assert robot_symbols["initialize"].kind == "T"


def test_raw_serial_is_linked(robot_symbols: dict[str, Symbol]) -> None:
    assert any(name.endswith("use_raw_serial()") for name in robot_symbols)


def test_lvgl_overrides_weak_display_stub(robot_symbols: dict[str, Symbol]) -> None:
    assert robot_symbols["display_initialize"].kind == "T"


@pytest.mark.parametrize("buffer", ["display_buffer_1", "display_buffer_2"])
def test_display_buffer_is_word_aligned(robot_symbols: dict[str, Symbol], buffer: str) -> None:
    assert robot_symbols[buffer].address % 4 == 0


@pytest.fixture(scope="module")
def section_addresses(robot: Path) -> dict[str, int]:
    output = subprocess.check_output(["arm-none-eabi-size", "-A", robot], text=True)
    addresses: dict[str, int] = {}
    for line in output.splitlines():
        if line.startswith("."):
            name, _, address = line.split()
            addresses[name] = int(address)
    return addresses


@pytest.mark.parametrize("section", [".rodata", ".data", ".bss"])
def test_section_is_8k_aligned(section_addresses: dict[str, int], section: str) -> None:
    assert section_addresses[section] % 8192 == 0


def test_timer_links_pros_and_libm(cache_home: Path) -> None:
    assert (build(TemplateKind.LIBRARY, "Timer", cache_home) / "Timer-example.elf").is_file()
