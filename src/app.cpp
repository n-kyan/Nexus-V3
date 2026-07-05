#include "app.h"
#include "home_module.h"

#include <memory>
#include <sstream>

namespace {
std::vector<std::string> Tokenize(const std::string& input) {
    std::vector<std::string> tokens;
    std::istringstream iss(input);
    std::string tok;
    while (iss >> tok) tokens.push_back(tok);
    return tokens;
}
}

void AppState::RegisterScreenCommand(const std::string& name) {
    registry.InsertCommand(name, [this, name](const std::vector<std::string>& args) {
        screens.SetActive(name);
        if (IModule* active = screens.GetActive())
            active->SetContext(args);
    });
}

AppState::AppState() {
    screens.AddModule(std::make_unique<HomeModule>());
    RegisterScreenCommand("home");
}

AppState::AppState(ImTextureID bg_texture, int bg_width, int bg_height) {
    screens.AddModule(std::make_unique<HomeModule>(bg_texture, bg_width, bg_height));
    RegisterScreenCommand("home");
}

void RunFrame(AppState& app, ImGuiIO& io) {
    if (!io.WantTextInput && ImGui::IsKeyPressed(ImGuiKey_Slash)) {
        app.command_line_open = true;
        app.command_buf[0] = '\0';
        app.command_error.clear();
    }

    if (app.command_line_open) {
        ImGuiViewport* vp = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(ImVec2(vp->Pos.x, vp->Pos.y + vp->Size.y - 40));
        ImGui::SetNextWindowSize(ImVec2(vp->Size.x, 40));
        ImGui::Begin("##CommandLine", nullptr,
            ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);

        if (!app.command_error.empty()) {
            ImGui::TextUnformatted(app.command_error.c_str());
            if (ImGui::IsKeyPressed(ImGuiKey_Enter) || ImGui::IsKeyPressed(ImGuiKey_KeypadEnter)) {
                app.command_line_open = false;
                app.command_buf[0] = '\0';
                app.command_error.clear();
            }
        } else {
            ImGui::SetKeyboardFocusHere();
            ImGuiInputTextFlags flags = ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_EscapeClearsAll;
            if (ImGui::InputText("##cmd", app.command_buf, IM_ARRAYSIZE(app.command_buf), flags)) {
                std::vector<std::string> tokens = Tokenize(app.command_buf);
                if (tokens.empty()) {
                    app.command_line_open = false;
                } else {
                    std::string name = tokens.front();
                    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
                    if (app.registry.Execute(name, args)) {
                        app.command_line_open = false;
                        app.command_buf[0] = '\0';
                    } else {
                        app.command_error = "That is not a command, press <enter> to clear";
                    }
                }
            }
        }
        ImGui::End();
    }

    app.screens.DrawActive();
}
