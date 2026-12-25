<img src="docs/icon.png" alt="Need for Speed: Most Wanted icon" width="128" height="128" align="right"/>

# Need for Speed: Most Wanted (Xbox 360) — native PC recompilation (static recomp) on Any360

**Status: Alpha.** Runs on Any360 0.1.1204 or later and plays a Quick Race: intro movies (WMV), title, menus, then a 3-car sprint (scripted input: `--any360_input_script`), back to the Quick Race menu afterwards. The library functions Any360 knows and this route calls run as native host code, checked against the game's own code: 10,000,000 calls, 0 different (`--any360_xdk_verify`, Any360 0.1.1204); binds no route has called yet are left out until one does. The menus' button prompts follow the player's bindings and pad family (keyboard shown as keys). Not checked yet: steering through a full race, audio, saves.

**Need for Speed: Most Wanted (2005) on PC, as native code.** This is an Xbox 360 recompilation: the game's PowerPC
executable is statically recompiled (a recomp, not an emulator) into a native PC program with
[ReXGlue](https://github.com/rexglue/rexglue-sdk) v0.10.0, and runs on [Any360](https://github.com/GaetanVigner/Any360):
native Xbox 360 system calls and a Vulkan renderer, for Windows and Linux.

**No game data and no game binaries are here.** You need your own copy of the game (the USA disc, title 454107D9).
The recompiled C++ is generated on your machine from your disc's `default.xex`.

<!-- progress:begin -->
[![Need for Speed: Most Wanted: rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 306 of 353 on `any360::sys`, 15 more in Any360 but not bound yet (ReXGlue answers them), 32 stubs |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 285 of 286 Xbox 360 GPU features |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 0 of 49,376 functions rewritten in C++ (0%) |

Updated 2026-12-25, built and tested with Any360 0.1.1439 (721e4d42). Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

## Build

1. Extract your disc into `game\` (or make `game\` a junction to it): `default.xex`, `NFS\`, `Movies\`.
2. `.\codegen.ps1` generates `generated\default` from `game\default.xex` (ReXGlue SDK, `-Sdk`).
3. `.\build.ps1` builds `out\build\nfsmw.exe` with Visual Studio's Clang against the ReXGlue SDK (`-Sdk`) and an Any360
   checkout (`-Any360`).
4. Run `out\build\nfsmw.exe` (it finds `game\` next to it or in the repository), or pass `--game_data_root=<folder>`.

## Layout

| Path | What |
|---|---|
| `nfsmw_manifest.toml` | ReXGlue codegen manifest |
| `config/` | function bounds and data-only functions the analyzer misses |
| `src/` | host app: Any360 GPU (`any360_graphics.cpp`), system calls (`any360_system.cpp`), controller lock |
| `tools/` | `find-missing-functions.py`, `dump_image` (decrypted guest image) |
| `docs/progress/` | progress notes |

## License

AGPL-3.0 (see [LICENSE](LICENSE)). Need for Speed and Most Wanted are trademarks of Electronic Arts; this project is
not affiliated with or endorsed by them.
