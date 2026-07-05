#pragma once
#import <Metal/Metal.h>
#include "imgui.h"

// Loads an image file from disk (PNG, etc. via ImageIO) and uploads it as an
// RGBA8 Metal texture. Returns ImTextureID_Invalid on failure. The texture is
// kept alive for the lifetime of the process.
ImTextureID LoadBackgroundTexture(id<MTLDevice> device, const char* path, int* out_width, int* out_height);
