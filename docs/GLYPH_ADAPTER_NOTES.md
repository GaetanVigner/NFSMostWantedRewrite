# Glyph adapter notes (src/glyph_adapter.cpp)

Why the adapter is built the way it is. What the code does is said in the code.

## Mechanism

Any360's mechanism A (glyph pages by texture address). This is how FEng draws a prompt:

1. A string holds a `$NAME$` token, for example `$JOY_EVENT_FENG_SELECT$`, which sub_82290120 adds.
2. The text renderer (sub_822D8158) hashes NAME with bStringHash (sub_8215D610).
3. It looks the texture up through sub_82220CB8 and draws it inline.

The button art is a texture pack named with multi-platform control names: CROSS, CIRCLE, SQUARE, TRIANGLE, L1/R1,
L2/R2, R3, START, BACK, SELECT, DPAD_*, LEFT/RIGHT_ANALOG. That pack is stored uncompressed in ZZDATA4.BIN at
0x1289C39C.

The adapter redraws those textures whole, one cell each. It needs no event-to-button table and no change to the
title's text.

Mechanism C was rejected. It would wrap the lookup and swap the hash, so the title would draw its own other button. That
gives no art for other pad families, and the JOY_EVENT names sit in a compressed pack that could not be read statically.

## Event-driven, no poll

The texture pack code has a release path, so the adapter hooks it instead of polling:

- **sub_8243F1D8** (TextureInfo) builds a texture's D3D header once its image is in memory. It is called from sub_8221FB00
  when a pack's images arrive.
- **sub_8243F390** (TextureInfo) gives the header back to its pool and unlinks it. It is called from sub_8221FC30 when a
  pack's images are unloaded, right after it clears +0x70.

Every unload and reload of a button texture goes through this pair, so the pages are set again only when one changes.
A poll was the first draft, and it was dropped for two reasons:

- it cost every frame;
- it could miss an unload and reload between two checks, and then keep a stale base address.

## Read at the build slot

These points come from the static reading only:

- The 2005 runtime's 40-byte texture header keeps its fetch constant at +0x10: the base in word 1, the size in word 2.
  The adapter only takes a texture whose header size matches the TextureInfo's +0x44 / +0x46.
- The JOY_EVENT_* textures are expected to take their image from the button textures through the image parent hash at
  TextureInfo +0x2C. If one has its own image, its hash goes into the table too.
- The 360 art of CROSS is expected to be the Xbox A button, and so on for the others. Check it on the first capture.
