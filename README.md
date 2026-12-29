# third-party

[Recipes](packages/) for third-party V5 libraries and tools published on [ryan4253/raidzerolib](https://prefix.dev/channels/@ryan4253/raidzerolib).

## Development

| Command | What it does |
| ------- | ------------ |
| `pixi run test <package>` | Build and test one package against published dependencies |
| `pixi run build` | Rebuild and test all packages together |
| `pixi run format` | Format |
| `pixi run lint` | Lint |
| `pixi run clean` | Remove builds including cached downloads |

When adding a new package, choose names that avoid shadowing conda-forge packages.
Use the `-v5` suffix for V5-specific adaptations.
