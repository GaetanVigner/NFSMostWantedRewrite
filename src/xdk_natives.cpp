// Need for Speed: Most Wanted's XDK library functions done by Any360's host code (any360/host/xdk_natives.h), beside
// the C runtime functions and the D3D GPU wait step that any360_bind_xdk_crt finds on its own (CMakeLists.txt). Each
// binding keeps the function's own code as its fallback; --any360_xdk_natives=false runs the functions' own code
// alone. Each address is the function with the same instructions as the one another title binds
// (tools/native_recognise.py on Any360's db/xdk.json). Every bind here is proven: by the in-game verify with calls at its
// own address, or, for the ones no route calls, by fn-handler's test on this title's own code (Any360 0.1.1439, 0
// different; the counts are in Any360's docs/NATIVES_TRACKING.md and db/native_proofs.json).
#include "any360/host/xdk_natives.h"

// C runtime.
ANY360_XDK_BIND(828501F8, CrtWcslen)
ANY360_XDK_BIND(828502F8, CrtWcsncpy)
ANY360_XDK_BIND(82850588, CrtWcscmp)
ANY360_XDK_BIND(826B9470, CrtStrncpy)
ANY360_XDK_BIND(826BC0C0, CrtStrchr)
ANY360_XDK_BIND(826BD840, CrtStrrchr)
ANY360_XDK_BIND(826BB468, CrtStrncat)
ANY360_XDK_BIND(828502E0, CrtToupper)
ANY360_XDK_BIND(826B9458, CrtTolower)
ANY360_XDK_BIND(826BB0B0, CrtFinite)
ANY360_XDK_BIND(826BB0D0, CrtIsnan)
ANY360_XDK_BIND(826C05F8, CrtSptype)
ANY360_XDK_BIND_WITH(826B9870, CrtAtan2, ::any360::xdk::CrtAtan2Build{0x828E1000})
ANY360_XDK_BIND(826B94D0, CrtGetExp)
ANY360_XDK_BIND(826C0580, CrtGetExp)
ANY360_XDK_BIND(826B94E8, CrtSetExp)
ANY360_XDK_BIND(826C0558, CrtSetExp)

// XAPI.
ANY360_XDK_BIND(8262ECF0, XapiGetLastError)
ANY360_XDK_BIND(8262ECA0, XapiSetLastError)
// XMemSet: its vectors stepped by the global 0x828F28A8.
ANY360_XDK_BIND_WITH(8289DB70, XMemSet, 0x828F28A8)

// libpng 1.0.5's png_read_filter_row.
ANY360_XDK_BIND(8267BB08, PngReadFilterRow)

// XAudio's fill, one loop at seven counts in this build.
ANY360_XDK_BIND_WITH(828613B8, XAudioFill, 128)
ANY360_XDK_BIND_WITH(82861488, XAudioFill, 256)
ANY360_XDK_BIND_WITH(82861350, XAudioFill, 512)
ANY360_XDK_BIND_WITH(828614F0, XAudioFill, 1024)
ANY360_XDK_BIND_WITH(82861420, XAudioFill, 2048)
ANY360_XDK_BIND_WITH(82861558, XAudioFill, 4096)
ANY360_XDK_BIND_WITH(828612E8, XAudioFill, 16384)

// D3D runtime functions that read no device field.
// FormatBlock: in-game verify with calls, 0 different (--any360_xdk_verify, Any360 0.1.1204: race route 103,410 calls,
// menus/saves/audio route 71,989 calls). Reading its code is not a proof; fn-handler's test on this title's code comes in
// landing 4.
ANY360_XDK_BIND(82587C80, D3dState<::any360::host::rexglue::xdk::d3d_state::FormatBlock>)
// D3D_TextureLevelBytes: this XDK build aligns the height to 32 blocks for every kind, the older runtimes' form
// (TextureLevelBytes32, Any360 0.1.1324; the build stops on the wrong form, tools/d3d_level_bytes.py). Proven: the
// in-game verify runs it with calls, 0 different (Any360 0.1.1324: race route 81,421 calls, menus/saves/audio route 53,644).
ANY360_XDK_BIND(82588068, D3dState<::any360::host::rexglue::xdk::d3d_state::TextureLevelBytes32>)
// D3D_FlushCpuCacheRange: in-game verify with calls at its own address, 0 different (Any360 0.1.1391: race route 519,891
// calls, menus/saves/audio route 50,700; db/native_proofs.json).
ANY360_XDK_BIND(825A23A8, D3dState<::any360::host::rexglue::xdk::d3d_state::FlushCpuRange>)
