// Need for Speed: Most Wanted's XDK library functions done by Any360's host code (any360/host/xdk_natives.h), beside
// the C runtime functions and the D3D GPU wait step that any360_bind_xdk_crt finds on its own (CMakeLists.txt). Each
// binding keeps the function's own code as its fallback; --any360_xdk_natives=false runs the functions' own code
// alone. Each address is the function with the same instructions as the one another title binds
// (tools/native_recognise.py on Any360's db/xdk.json). Only binds the verify run called are here (0 different over
// 10 M calls on Any360 0.1.1204); the ones no route has called yet wait on the branch work/any360-0.1.1204.
#include "any360/host/xdk_natives.h"

// C runtime.
ANY360_XDK_BIND(826B9470, CrtStrncpy)
ANY360_XDK_BIND(826B9458, CrtTolower)
ANY360_XDK_BIND(826BB0D0, CrtIsnan)
ANY360_XDK_BIND(826B94D0, CrtGetExp)
ANY360_XDK_BIND(826C0580, CrtGetExp)
ANY360_XDK_BIND(826B94E8, CrtSetExp)
ANY360_XDK_BIND(826C0558, CrtSetExp)

// XAPI.
ANY360_XDK_BIND(8262ECF0, XapiGetLastError)
ANY360_XDK_BIND(8262ECA0, XapiSetLastError)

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
