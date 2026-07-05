#pragma once
#import <Metal/Metal.h>
#include "app.h"

// Builds the AppState, including loading any Metal-backed resources (e.g.
// the home screen background texture) that require the device. Keeps
// main.mm free of app-specific setup beyond this one call.
AppState CreateAppState(id<MTLDevice> device);
