// Need for Speed: Most Wanted's pad prompts on Any360's glyph sets (glyph_adapter.cpp): the button textures the title
// loads are recorded as their headers are built and forgotten as they are released. Started once the
// graphics are bound, stopped before the runtime shuts down.
#pragma once

namespace nfsmw {

void StartGlyphAdapter();
void StopGlyphAdapter();

}  // namespace nfsmw
