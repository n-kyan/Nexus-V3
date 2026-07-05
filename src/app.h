#pragma once
#include "imgui.h"
#include "command_registry.h"
#include "screen_manager.h"

struct AppState {
    CommandRegistry registry;
    ScreenManager screens;
    bool command_line_open = false;
    char command_buf[256] = "";
    std::string command_error;

    AppState();
    AppState(ImTextureID bg_texture, int bg_width, int bg_height);

    // Registers a command `name` that switches to the screen `name` and
    // forwards the command's args to it via IModule::SetContext.
    void RegisterScreenCommand(const std::string& name);
};

void RunFrame(AppState& app, ImGuiIO& io);
