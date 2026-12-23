// Need for Speed: Most Wanted's pad prompts drawn with Any360's glyph sets (Any360 docs/GLYPHS.md, section 4: this
// title's adapter, mechanism A).
//
// FEng's text renderer (sub_822D8158) draws "$NAME$" in a string as the texture whose name hash is bStringHash(NAME)
// (sub_8215D610: -1, then * 33 + each byte, a-z upper-cased), looked up by sub_82220CB8; the frontend prompts are
// such tokens ("$JOY_EVENT_FENG_SELECT$", added by sub_82290120). Each JOY_EVENT texture takes its image from a
// button texture (its image parent hash at +0x2C), and the button textures carry the multi-platform names of the
// controls: CROSS, CIRCLE, SQUARE, TRIANGLE, L1, R1, L2, R2, R3, START, BACK, SELECT, the D-pad's and the sticks'.
// Each of those is one whole-texture cell, redrawn at 4x with the glyph of what its control is bound to on the pad
// in the player's hands (any360::gfx::GlyphPages, through texture patches: guest memory is not written). A swap of A
// and B puts B's glyph in CROSS's texture; another family (PlayStation, Switch, keyboard) its own art.
//
// TextureInfo (0x7C bytes, the texture pack's chunk 0x33310004): +0x00 its platform info, +0x0C its name (24 bytes),
// +0x24 its name hash, +0x44 / +0x46 its width and height, +0x70 its image once loaded. Platform info (32 bytes,
// chunk 0x33310005): +0x18 the D3D texture header (40 bytes, the 2005 runtime's), whose fetch constant is at +0x10.
// sub_8243F1D8 (the TextureInfo) builds that header once the image is in memory, and sub_8243F390 (the TextureInfo)
// gives it back when the image is released (sub_8221FC30, a pack's images unloaded). Both are bound here: a button
// texture's page is added when its header is built and removed when it is given back, and the glyph pages are set
// again at each change.
#include "glyph_adapter.h"

#include <bit>
#include <cstring>
#include <map>
#include <mutex>
#include <vector>

#include <rex/logging.h>
#include <rex/runtime.h>

#include "any360/gfx/glyph_pages.h"
#include "any360/host/rexglue.h"

#ifdef _WIN32
#include <windows.h>
#endif

namespace nfsmw {
namespace {

constexpr uint32_t kInfoPlat = 0x00, kInfoHash = 0x24, kInfoWidth = 0x44, kInfoHeight = 0x46, kInfoImage = 0x70;
constexpr uint32_t kPlatHeader = 0x18, kHeaderFetch = 0x10;

uint8_t* g_base = nullptr;

bool Readable(uint32_t address, uint32_t size) {
  if (!address || uint64_t(address) + size > 0x100000000ull) return false;
#ifdef _WIN32
  static thread_local uintptr_t ok_begin = 0, ok_end = 0;
  const uintptr_t p = reinterpret_cast<uintptr_t>(g_base + address);
  if (p >= ok_begin && p + size <= ok_end) return true;
  MEMORY_BASIC_INFORMATION info;
  if (!VirtualQuery(reinterpret_cast<void*>(p), &info, sizeof(info)) || info.State != MEM_COMMIT ||
      (info.Protect & (PAGE_NOACCESS | PAGE_GUARD)) || !info.Protect) {
    return false;
  }
  ok_begin = reinterpret_cast<uintptr_t>(info.BaseAddress);
  ok_end = ok_begin + info.RegionSize;
  return p + size <= ok_end;
#else
  return true;
#endif
}

uint32_t U32(uint32_t address) {
  if (!Readable(address, 4)) return 0;
  uint32_t v;
  std::memcpy(&v, g_base + address, 4);
  return std::byteswap(v);
}

uint16_t U16(uint32_t address) {
  if (!Readable(address, 2)) return 0;
  uint16_t v;
  std::memcpy(&v, g_base + address, 2);
  return std::byteswap(v);
}

constexpr uint32_t NameHash(const char* name) {
  uint32_t h = 0xFFFFFFFFu;
  for (; *name; ++name) {
    const char c = (*name >= 'a' && *name <= 'z') ? char(*name & 0x5F) : *name;
    h = h * 33 + uint32_t(int8_t(c));
  }
  return h;
}
static_assert(NameHash("CROSS") == 0x02959349u);
static_assert(NameHash("START") == 0x03B7F86Du);

using any360::sys::XboxControl;
using Form = any360::gfx::GlyphCell::Form;
struct ButtonTexture {
  uint32_t hash;
  XboxControl control;
  Form form;
};
constexpr ButtonTexture kButtons[] = {
    {NameHash("CROSS"), XboxControl::kA, Form::kAsBound},
    {NameHash("CIRCLE"), XboxControl::kB, Form::kAsBound},
    {NameHash("SQUARE"), XboxControl::kX, Form::kAsBound},
    {NameHash("TRIANGLE"), XboxControl::kY, Form::kAsBound},
    {NameHash("L1"), XboxControl::kLb, Form::kAsBound},
    {NameHash("R1"), XboxControl::kRb, Form::kAsBound},
    {NameHash("L2"), XboxControl::kLt, Form::kAsBound},
    {NameHash("R2"), XboxControl::kRt, Form::kAsBound},
    {NameHash("R3"), XboxControl::kRs, Form::kAsBound},
    {NameHash("START"), XboxControl::kStart, Form::kAsBound},
    {NameHash("BACK"), XboxControl::kBack, Form::kAsBound},
    {NameHash("SELECT"), XboxControl::kBack, Form::kAsBound},
    {NameHash("DPAD_UP"), XboxControl::kUp, Form::kAsBound},
    {NameHash("DPAD_DOWN"), XboxControl::kDown, Form::kAsBound},
    {NameHash("DPAD_LEFT"), XboxControl::kLeft, Form::kAsBound},
    {NameHash("DPAD_RIGHT"), XboxControl::kRight, Form::kAsBound},
    {NameHash("DPAD"), XboxControl::kUp, Form::kWholeStick},
    {NameHash("LEFT_ANALOG"), XboxControl::kLeftX, Form::kWholeStick},
    {NameHash("RIGHT_ANALOG"), XboxControl::kRightX, Form::kWholeStick},
};

const ButtonTexture* ButtonOf(uint32_t hash) {
  for (const ButtonTexture& b : kButtons) {
    if (b.hash == hash) return &b;
  }
  return nullptr;
}

// A recorded button texture's page (its whole image one cell), or a page with no cells when the TextureInfo no longer
// holds a loaded button texture of the size its header gives.
any360::gfx::GlyphPage ReadButton(uint32_t info) {
  any360::gfx::GlyphPage page;
  const ButtonTexture* button = ButtonOf(U32(info + kInfoHash));
  if (!button || !U32(info + kInfoImage)) return page;
  const uint32_t plat = U32(info + kInfoPlat);
  const uint32_t header = plat ? U32(plat + kPlatHeader) : 0;
  if (!header) return page;
  const uint32_t word1 = U32(header + kHeaderFetch + 4), word2 = U32(header + kHeaderFetch + 8);
  const uint32_t width = (word2 & 0x1FFF) + 1, height = ((word2 >> 13) & 0x1FFF) + 1;
  if (width != U16(info + kInfoWidth) || height != U16(info + kInfoHeight)) return page;
  page.base = word1 & 0xFFFFF000u;
  page.width = width;
  page.height = height;
  if (page.base) page.cells.push_back({0, 0, width, height, 0, button->control, button->form});
  return page;
}

std::mutex g_mutex;
std::map<uint32_t, any360::gfx::GlyphPage> g_buttons;  // the button textures whose headers are built, by TextureInfo

void Publish() {
  std::vector<any360::gfx::GlyphPage> pages;
  for (const auto& [info, page] : g_buttons) {
    bool seen = false;
    for (const auto& p : pages) seen |= p.base == page.base;
    if (!seen) pages.push_back(page);
  }
  REXLOG_INFO("NFS MW glyphs: {} button textures", pages.size());
  any360::host::rexglue::SetGlyphPages(std::move(pages));
}

void Built(uint32_t info) {
  std::lock_guard lock(g_mutex);
  if (!g_base || !ButtonOf(U32(info + kInfoHash))) return;
  any360::gfx::GlyphPage page = ReadButton(info);
  if (page.cells.empty()) return;
  g_buttons[info] = std::move(page);
  Publish();
}

void Released(uint32_t info) {
  std::lock_guard lock(g_mutex);
  if (g_base && g_buttons.erase(info)) Publish();
}

}  // namespace

void StartGlyphAdapter() {
  rex::Runtime* runtime = rex::Runtime::instance();
  if (!runtime || !runtime->memory()) return;
  std::lock_guard lock(g_mutex);
  g_base = runtime->memory()->virtual_membase();
}

void StopGlyphAdapter() {
  std::lock_guard lock(g_mutex);
  g_base = nullptr;
  g_buttons.clear();
}

}  // namespace nfsmw

// A TextureInfo's D3D header built once its image is in memory (r3 the TextureInfo): the title's own code, then a
// button texture's page added.
extern "C" void __imp__sub_8243F1D8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_8243F1D8(PPCContext& __restrict ctx, uint8_t* base) {
  const uint32_t info = ctx.r3.u32;
  __imp__sub_8243F1D8(ctx, base);
  nfsmw::Built(info);
}

// A TextureInfo's D3D header given back as its image is released (r3 the TextureInfo): its page removed, then the
// title's own code.
extern "C" void __imp__sub_8243F390(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_8243F390(PPCContext& __restrict ctx, uint8_t* base) {
  nfsmw::Released(ctx.r3.u32);
  __imp__sub_8243F390(ctx, base);
}
