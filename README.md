# third-party

Recipes for other projects' code, published on
[ryan4253/raidzerolib](https://prefix.dev/channels/@ryan4253/raidzerolib). All packages should be prefixed `rz-` so they
never shadow a conda-forge package.

| Package     | Upstream                                                         | Use in CMake                                      |
| ----------- | ---------------------------------------------------------------- | ------------------------------------------------- |
| `rz-au`     | [Au](https://github.com/aurora-opensource/au), units library     | `find_package(Au)`, `Au::au`                      |
| `rz-corral` | [corral](https://github.com/hudson-trading/corral), coroutines   | `find_package(corral)`, `corral::corral`          |

## Building

```sh
pixi run build
```

## Licenses

The files in this repository are MIT licensed. Each package carries its upstream license.
