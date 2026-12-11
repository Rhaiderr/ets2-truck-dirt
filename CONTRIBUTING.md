# Contributing to Truck Dirt

Thanks for helping! Bug reports, logs from setups we cannot reproduce (other GPUs, graphics mods, D3D11 wrappers)
and pull requests are all welcome. Issues and pull requests may be written in English or Portuguese.

## Reporting a bug

Use the **Bug report** template and attach, from `Documents\<game>\TruckDirt\`:

- `gpu_probe.log` (the most useful file: what the plugin saw on the GPU) and `configs.log`;
- your `ets2_truck_dirt.ini` if you changed it;
- the list of `.dll` files in `<game folder>\bin\win_x64\` and `bin\win_x64\plugins\` (ReShade, graphics mods
  and other plugins hook the same functions).

## Building

See [README-dev.md](README-dev.md#build-windows-visual-studio-2022-cmake-320). Everything needed is in the
repository, including the SCS Telemetry SDK 1.16 headers. The portable tests run anywhere with a C++17 compiler:

```bash
tools/run_tests.sh
```

They compare against `testdata/baseline/`. A change that alters a baseline must explain why in the pull request.

## Code rules

These come from problems we already hit; please keep them:

- **Simulate per km and per game minute, never per frame.** The result must not depend on the FPS.
- **Pixel shaders write one render target only.** Some graphics mods fail with two outputs and a dynamic loop.
- **MSVC 2022 limits a string literal to 16,380 characters (C2026).** Split a longer shader into several
  `R"(...)"` literals, as in `src/dust_shader.h`.
- Code and comments in English.
- Never commit files extracted from the game (models, textures, shaders, the executable) or binaries.

## Pull requests

- One topic per pull request, based on `main`.
- Say how you tested: offline tests, `probetest` (Windows), and in game (ETS2 or ATS, version, truck).
- CI (portable tests on gcc/clang, MSVC build of the DLL) must pass.
- Releases (the DLL and the zip) are published only by the maintainer, from this repository.

## License

By contributing you agree that your contribution is licensed under the
[GNU General Public License v3.0 or later](LICENSE), like the rest of the project.
