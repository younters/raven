// SPDX-License-Identifier: MIT
// Presentation for unix libraries other than the pinned graphics drivers. A library draws into IOSurface-backed
// textures, and the Cocoa desktop shows each finished frame in a guest window, as it shows DXMT's.
//
// Link unix_present.m, dxmt/presentation.m and dxmt/checked_memory.c (built without ARC) into the library: x86_64 for the
// Rosetta agent, arm64 for the FEX host, which initializes them when it loads the library through RAVEN_UNIXLIB_PATH. Until it does,
// raven_present_available() is 0 and the library can use another presentation path; under Wine it stays 0.
#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
// Pixel formats: MTLPixelFormatRGBA8Unorm (70) and MTLPixelFormatBGRA8Unorm (80).
int raven_present_available(void);
// A layer on guest window `hwnd` drawing with `device` (an id<MTLDevice>); NULL if presentation is unavailable.
void *raven_present_layer(uint64_t hwnd, void *device);
// Sets the size of the frames drawn next. Frames of an earlier size are dropped. Returns 0 on success.
int raven_present_resize(void *layer, uint32_t width, uint32_t height, uint32_t format);
// The next frame to draw. Waits up to 100 ms for a free surface; after that it returns a frame the desktop will not
// show, so the caller can always encode. NULL only when a surface cannot be made.
void *raven_present_drawable(void *layer);
// The frame's texture (an id<MTLTexture>, owned by the frame).
void *raven_present_texture(void *drawable);
// Shows the frame once `command_buffer` (an id<MTLCommandBuffer>, not yet committed) completes, no sooner than
// `minimum_duration` seconds after the layer's previous frame (0: as soon as it completes). Returns 0 on success.
int raven_present_commit(void *drawable, void *command_buffer, double minimum_duration);
void raven_present_release(void *layer);
#ifdef __cplusplus
}
#endif
