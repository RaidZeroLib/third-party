# third-party

Recipes for other projects' code, published on
[ryan4253/raidzerolib](https://prefix.dev/channels/@ryan4253/raidzerolib). Choose names that avoid
shadowing conda-forge packages. Use the `-v5` suffix for V5-specific adaptations.

| Package     | Upstream                                           | Use in CMake                             |
| ----------- | -------------------------------------------------- | ---------------------------------------- |
| `rz-au`     | [Au](https://github.com/aurora-opensource/au)      | `find_package(Au)`, `Au::au`             |
| `corral-v5` | [corral](https://github.com/hudson-trading/corral) | `find_package(corral)`, `corral::corral` |

## Building

```sh
pixi run build
```

## Licenses

The files in this repository are MIT licensed. Each package carries its upstream license.
