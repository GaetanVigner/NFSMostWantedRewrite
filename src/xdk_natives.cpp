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
// FormatBlock: proved over every input by reading this title's copy in full (a pure function of the format; the
// same result as Any360's table for every format, the same two writes in the same order) and by fn-handler's automatic
// test on this title's code, not by a self-test launch.
ANY360_XDK_BIND(82587C80, D3dState<::any360::host::rexglue::xdk::d3d_state::FormatBlock>)
// D3D_TextureLevelBytes 82588068 is not bound: this XDK build aligns the height to 32 blocks for every kind, and
// Any360's native skips that for kind 0 (newer builds); fn-handler sends the variant for this build.
