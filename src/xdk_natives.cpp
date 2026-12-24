// Need for Speed: Most Wanted's XDK library functions done by Any360's host code (any360/host/xdk_natives.h), beside
// the C runtime functions and the D3D GPU wait step that any360_bind_xdk_crt finds on its own (CMakeLists.txt). Each
// binding keeps the function's own code as its fallback; --any360_xdk_natives=false runs the functions' own code
// alone. Each address is the function with the same instructions as the one another title binds
// (tools/native_recognise.py on Any360's db/xdk.json).
#include "any360/host/xdk_natives.h"

// C runtime.
ANY360_XDK_BIND(828501F8, CrtWcslen)
ANY360_XDK_BIND(828502F8, CrtWcsncpy)
ANY360_XDK_BIND(82850588, CrtWcscmp)
ANY360_XDK_BIND(826B9470, CrtStrncpy)
ANY360_XDK_BIND(826BC0C0, CrtStrchr)
ANY360_XDK_BIND(826BB468, CrtStrncat)
ANY360_XDK_BIND(828502E0, CrtToupper)
ANY360_XDK_BIND(826B9458, CrtTolower)
ANY360_XDK_BIND(826BB0B0, CrtFinite)
ANY360_XDK_BIND(826BB0D0, CrtIsnan)
ANY360_XDK_BIND(826C05F8, CrtSptype)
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

// D3D runtime functions that read no device field.
ANY360_XDK_BIND(82587C80, D3dState<::any360::host::rexglue::xdk::d3d_state::FormatBlock>)
// D3D_TextureLevelBytes 82588068 is not bound: this XDK build aligns the height to 32 blocks for every kind, and
// Any360's native skips that for kind 0 (newer builds); fn-handler sends the variant for this build.

// XAudio's fill, one loop at seven counts in this build (fn-handler, Any360 0.1.1174): the five sizes its unit tests
// cover. 828613B8 (128) and 828612E8 (16384) wait for their tests.
ANY360_XDK_BIND_WITH(82861488, XAudioFill, 256)
ANY360_XDK_BIND_WITH(82861350, XAudioFill, 512)
ANY360_XDK_BIND_WITH(828614F0, XAudioFill, 1024)
ANY360_XDK_BIND_WITH(82861420, XAudioFill, 2048)
ANY360_XDK_BIND_WITH(82861558, XAudioFill, 4096)

// Matched by fn-handler (Any360 0.1.1222); need Any360 0.1.1222 or later.
ANY360_XDK_BIND(826BD840, CrtStrrchr)                                               // strrchr
ANY360_XDK_BIND_WITH(826B9870, CrtAtan2, ::any360::xdk::CrtAtan2Build{0x828E1000})  // atan2
ANY360_XDK_BIND(825A23A8, D3dState<::any360::host::rexglue::xdk::d3d_state::FlushCpuRange>)  // D3D_FlushCpuCacheRange
