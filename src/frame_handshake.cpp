// Need for Speed: Most Wanted's deferred-command handoff, rewritten natively: the two Sleep(0) loops wait on a host
// condition variable instead of spinning (docs/NATIVE_REWRITES.md, entry 1).
//
// The handoff is one guest word, 0x82A2CF40, written only by sub_82441EF0 (1: the frame's queue at 0x82909650 is
// ready) and by the worker sub_82441B60 (0: the queue has run). sub_82441B60 and sub_82441DB0 are bound here whole,
// their statements kept from the recompiled code except the wait; sub_82441EF0 runs its own code, then notifies.
//
// Off by default: --nfsmw_handshake_native=true turns it on, so one executable runs both arms of the A/B. Off, the three
// functions run the title's own code (the Sleep(0) loops).
#include <rex/cvar.h>

#include <chrono>
#include <condition_variable>
#include <mutex>

#include "nfsmw_pch.h"

DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(sub_82619C50);
DECLARE_REX_FUNC(sub_8262EA20);
DECLARE_REX_FUNC(sub_823C8290);
DECLARE_REX_FUNC(sub_8262DC20);

REXCVAR_DEFINE_BOOL(nfsmw_handshake_native, false, "NFSMW",
                    "Wait on a host condition variable instead of the title's Sleep(0) loops at the frame handoff");

namespace nfsmw {
namespace {

// Read once: the worker's loop never returns, so all three functions must agree for the whole run.
bool Native() {
  static const bool native = REXCVAR_GET(nfsmw_handshake_native);
  return native;
}

constexpr uint32_t kHandoff = 0x82A2CF40;
constexpr auto kSafety = std::chrono::milliseconds(2);  // a missed notification costs at most this

std::mutex g_mutex;
std::condition_variable g_changed;

void Notify() {
  { std::lock_guard lock(g_mutex); }
  g_changed.notify_all();
}

// Waits while the handoff word equals `value` (the loops' Sleep(0) spin).
void WaitWhile(uint8_t* base, int32_t value) {
  if (int32_t(REX_LOAD_U32(kHandoff)) != value) return;
  std::unique_lock lock(g_mutex);
  while (int32_t(REX_LOAD_U32(kHandoff)) == value) g_changed.wait_for(lock, kSafety);
}

}  // namespace
}  // namespace nfsmw

extern "C" void __imp__sub_82441EF0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82441B60(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82441DB0(PPCContext& __restrict ctx, uint8_t* base);

extern "C" void sub_82441EF0(PPCContext& __restrict ctx, uint8_t* base) {
  __imp__sub_82441EF0(ctx, base);  // fills the queue, stores 1
  if (nfsmw::Native()) nfsmw::Notify();
}

// The worker's loop: sub_82441CF0 calls it on its own thread after starting the one for 82441CC8. Never returns.
extern "C" void sub_82441B60(PPCContext& __restrict ctx, uint8_t* base) {
  if (!nfsmw::Native()) return __imp__sub_82441B60(ctx, base);
  PPCRegister temp{};
  ctx.r12.u64 = ctx.lr;
  ctx.lr = 0x82441B68;
  __savegprlr_23(ctx, base);
  uint32_t ea = -176 + ctx.r1.u32;
  REX_STORE_U32(ea, ctx.r1.u32);
  ctx.r1.u32 = ea;
  ctx.lr = 0x82441B70;
  sub_82619C50(ctx, base);
  REX_STORE_U32(0x82A2CF48, ctx.r3.u32);  // the thread's value, in a global and in its TLS slot 1
  REX_STORE_U32(4 + REX_LOAD_U32(ctx.r13.u32 + 0), ctx.r3.u32);
  constexpr uint32_t kQueue = 0x82909650, kStats = 0x82A2CF60, kLabel = 0x8208F438;
  for (;;) {
    nfsmw::WaitWhile(base, 0);
    const uint32_t stats = REX_LOAD_U32(kStats);
    const uint32_t t0 = uint32_t(REX_QUERY_TIMEBASE() >> 2);
    if (REX_LOAD_U32(stats + 10376) != 0) {
      ctx.lr = 0x82441BE8;
      sub_8262EA20(ctx, base);
    }
    ctx.lr = 0x82441BEC;
    sub_8262EA20(ctx, base);
    REX_STORE_U32(stats + 10376, ctx.r3.u32);
    // Run the queue until it is empty: [+12] 0, or [+8] set and [+0] == [+4].
    for (;;) {
      if (REX_LOAD_U32(kQueue + 12) == 0) break;
      if (REX_LOAD_U8(kQueue + 8) != 0 && REX_LOAD_U32(kQueue + 0) == REX_LOAD_U32(kQueue + 4)) break;
      ctx.r3.u64 = kQueue;
      ctx.r4.u64 = uint32_t(REX_LOAD_U32(kQueue + 0) - REX_LOAD_U32(kQueue + 4));
      ctx.lr = 0x82441C5C;
      sub_823C8290(ctx, base);
    }
    const uint32_t elapsed = uint32_t(REX_QUERY_TIMEBASE() >> 2) - t0;
    const uint32_t stats2 = REX_LOAD_U32(kStats);
    ctx.r5.u64 = REX_LOAD_U32(ctx.r1.u32 + 24);
    ctx.r4.u64 = kLabel;
    REX_STORE_U32(nfsmw::kHandoff, 0);
    REX_STORE_U32(stats2 + 10376, 0);
    nfsmw::Notify();  // sub_82441DB0's waiters
    ctx.fpscr.disableFlushMode();
    temp.u32 = REX_LOAD_U32(0x82A2BEF8);  // ticks to milliseconds
    ctx.f1.f64 = double(float(double(float(double(int64_t(elapsed)))) * double(temp.f32)));
    temp.f32 = float(ctx.f1.f64);
    REX_STORE_U32(ctx.r1.u32 + 20, temp.u32);
    REX_STORE_U32(0x82A2CF30, temp.u32);
    ctx.r3.u64 = ctx.r5.u64 | (uint64_t(temp.u32) << 32);
    ctx.lr = 0x82441CC4;
    sub_8262DC20(ctx, base);  // the title's timing report
  }
}

// Called before the main thread touches what the queue uses: reports the time since 0x82A2CF3C, then waits for the
// worker when a queue is in flight.
extern "C" void sub_82441DB0(PPCContext& __restrict ctx, uint8_t* base) {
  if (!nfsmw::Native()) return __imp__sub_82441DB0(ctx, base);
  PPCRegister temp{};
  ctx.r12.u64 = ctx.lr;
  REX_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
  REX_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
  uint32_t ea = -112 + ctx.r1.u32;
  REX_STORE_U32(ea, ctx.r1.u32);
  ctx.r1.u32 = ea;
  const uint32_t elapsed = uint32_t(REX_QUERY_TIMEBASE() >> 2) - REX_LOAD_U32(0x82A2CF3C);
  ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 24);
  ctx.r4.u64 = 0x8208F458;
  ctx.fpscr.disableFlushMode();
  temp.u32 = REX_LOAD_U32(0x82A2BEF8);
  ctx.f1.f64 = double(float(double(float(double(int64_t(elapsed)))) * double(temp.f32)));
  temp.f32 = float(ctx.f1.f64);
  REX_STORE_U32(ctx.r1.u32 + 20, temp.u32);
  REX_STORE_U32(0x82A2CF34, temp.u32);
  ctx.r3.u64 = ctx.r9.u64 | (uint64_t(temp.u32) << 32);
  ctx.lr = 0x82441E24;
  sub_8262DC20(ctx, base);
  if (int32_t(REX_LOAD_U32(0x828FBB50)) != 0) nfsmw::WaitWhile(base, 1);
  ctx.r1.s64 = ctx.r1.s64 + 112;
  ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 + -8);
  ctx.lr = ctx.r12.u64;
  ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 + -16);
}
