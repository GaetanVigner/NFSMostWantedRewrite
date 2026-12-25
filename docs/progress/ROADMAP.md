# Need for Speed: Most Wanted: roadmap

Generated on 2026-12-25 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

306 of 353 imports run on `any360::sys`; 47 do not yet.

| Group | Calls to switch | Opt-in | Ready in Any360 | In Any360, not bound | Missing in Any360 |
|---|---|---|---|---|---|
| stateless | 3 | 0 | 0 | 0 | 3 |
| xam | 29 | 0 | 0 | 0 | 29 |
| video | 15 | 0 | 0 | 15 | 0 |

<details><summary>stateless: 3 calls</summary>

`XeCryptBnQwNeRsaKeyGen` (stub) `XeCryptBnQwNeRsaPrvCrypt` (stub) `XeKeysQwNeRsaPrvCrypt` (stub)

</details>

<details><summary>xam: 29 calls</summary>

`NetDll_XNetGetConnectStatus` (stub) `NetDll_XNetRegisterKey` (stub) `NetDll_XNetSetOpt` (stub) `NetDll_XNetUnregisterKey` (stub) `NetDll_XnpCapture` (stub) `NetDll_XnpConfig` (stub) `NetDll_XnpConfigUPnP` (stub) `NetDll_XnpEthernetInterceptRecv` (stub) `NetDll_XnpEthernetInterceptSetCallbacks` (stub) `NetDll_XnpEthernetInterceptXmit` (stub) `NetDll_XnpGetActiveSocketList` (stub) `NetDll_XnpGetConfigStatus` (stub) `NetDll_XnpGetVlanXboxName` (stub) `NetDll_XnpLoadConfigParams` (stub) `NetDll_XnpLoadMachineAccount` (stub) `NetDll_XnpLogonClearQEvent` (stub) `NetDll_XnpLogonGetQFlags` (stub) `NetDll_XnpLogonGetQVals` (stub) `NetDll_XnpLogonSetPState` (stub) `NetDll_XnpLogonSetQEvent` (stub) `NetDll_XnpLogonSetQFlags` (stub) `NetDll_XnpLogonSetQVals` (stub) `NetDll_XnpNoteSystemTime` (stub) `NetDll_XnpRegisterKeyForCallerType` (stub) `NetDll_XnpSaveConfigParams` (stub) `NetDll_XnpSaveMachineAccount` (stub) `NetDll_XnpSetVlanXboxName` (stub) `NetDll_XnpUnregisterKeyForCallerType` (stub) `XamUserCreatePlayerEnumerator` (stub)

</details>

<details><summary>video: 15 calls</summary>

`VdEnableDisableClockGating` (unbound) `VdGetCurrentDisplayGamma` (unbound) `VdGetCurrentDisplayInformation` (unbound) `VdGetGraphicsAsicID` (unbound) `VdInitializeEDRAM` (unbound) `VdIsHSIOTrainingSucceeded` (unbound) `VdPersistDisplay` (unbound) `VdQuerySystemCommandBuffer` (unbound) `VdQueryVideoFlags` (unbound) `VdQueryVideoMode` (unbound) `VdRetrainEDRAM` (unbound) `VdRetrainEDRAMWorker` (unbound) `VdSetDisplayMode` (unbound) `VdSetSystemCommandBuffer` (unbound) `XGetVideoMode` (unbound)

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: by default (`--any360_gpu=false` for ReXGlue's GPU); intro movies, menus and a Quick Race drawn through `any360::gfx`; the pad prompts on Any360's glyph sets.

- The uncapped frame rate and its bound are not measured yet on Any360 0.1.1403 or later (the last profile run was capped by vsync).

GPU features `any360::gfx` does not handle yet (1 of 286; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|
| texture formats | k_1_REVERSE |

## 3. Any360 as the host

Shared by every title (Any360's own roadmap); the title follows once they land.

| Any360 step | What | State |
|---|---|---|
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |

## 4. Library and middleware code

SDK code linked into the executable is not decompiled: Any360 provides the same service natively and the whole range goes.

| Library range | Functions | Instructions | Replaced | Verified in the sandbox | Left |
|---|---|---|---|---|---|
| XDK D3DX and XGraphics (shader compiler) | 1,841 | 135,566 | 1 | 0 | 1,840 |
| XDK Xbox Live and voice (XOnline, XHV) | 887 | 48,034 | 0 | 0 | 887 |
| C runtime (CRT) | 700 | 37,895 | 17 | 0 | 683 |
| XDK D3D runtime | 1,237 | 37,170 | 3 | 0 | 1,234 |
| XDK audio (XAudio, XMA) | 1,131 | 32,927 | 7 | 0 | 1,124 |
| XAPI (Win32 layer over the kernel and XAM) | 313 | 10,621 | 3 | 0 | 310 |

Third-party middleware the game links (physics, AI, scripting, video and the like) is neither the game's own code nor something Any360 provides. It is not rewritten function by function: it stays recompiled, or is replaced by the vendor's library for the target platform (or an open implementation) once the game's code around it is portable.

| Middleware | Functions | Instructions |
|---|---|---|
| Lua 5.0 | 306 | 12,613 |

## 5. Game code as portable C++

49,376 of 49,376 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| code 823xxxxx | 10,422 | 243,158 | 0 | 0 |
| code 821xxxxx | 10,221 | 255,821 | 0 | 0 |
| code 824xxxxx | 8,481 | 256,424 | 0 | 0 |
| code 822xxxxx | 7,349 | 256,634 | 0 | 0 |
| code 825xxxxx | 6,059 | 217,784 | 0 | 0 |
| code 828xxxxx | 2,152 | 115,349 | 0 | 0 |
| code 826xxxxx | 1,913 | 88,222 | 0 | 0 |
| code 827xxxxx | 1,460 | 260,866 | 0 | 0 |
| code 820xxxxx | 1,319 | 32,317 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).
