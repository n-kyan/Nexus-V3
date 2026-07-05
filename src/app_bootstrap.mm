#include "app_bootstrap.h"
#include "texture_loader.h"

AppState CreateAppState(id<MTLDevice> device) {
    int bg_width, bg_height;
    ImTextureID bg_texture = LoadBackgroundTexture(device, "assets/backgrounds/option_2-9x.png", &bg_width, &bg_height);
    return AppState(bg_texture, bg_width, bg_height);
}
