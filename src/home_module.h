#pragma once
#include "imgui.h"
#include "module.h"

class HomeModule : public IModule {
public:
    HomeModule() = default;
    HomeModule(ImTextureID bg_texture, int bg_width, int bg_height)
        : bg_texture_(bg_texture), bg_width_(bg_width), bg_height_(bg_height) {}

    const char* Name() const override { return "home"; }

    void Draw() override {
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->Pos);
        ImGui::SetNextWindowSize(viewport->Size);

        ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                  ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBackground |
                                  ImGuiWindowFlags_NoBringToFrontOnFocus;

        ImDrawList* bg_draw_list = ImGui::GetBackgroundDrawList();

        // Flat fallback fill, shown if no background image was loaded, and as
        // pillarbox filler when the window is wider than the scaled image.
        bg_draw_list->AddRectFilled(
            viewport->Pos,
            ImVec2(viewport->Pos.x + viewport->Size.x, viewport->Pos.y + viewport->Size.y),
            IM_COL32(18, 18, 24, 255));

        if (bg_texture_ != ImTextureID_Invalid && bg_height_ > 0) {
            // Scale is driven by viewport height only, so the image never
            // resizes when just the width changes -- it's cropped or
            // pillarboxed instead. This keeps the image's native aspect
            // ratio fixed regardless of window shape.
            float scale = viewport->Size.y / (float)bg_height_;
            float draw_width = bg_width_ * scale;
            float x_offset = (viewport->Size.x - draw_width) * 0.5f;

            ImVec2 p_min(viewport->Pos.x + x_offset, viewport->Pos.y);
            ImVec2 p_max(p_min.x + draw_width, viewport->Pos.y + viewport->Size.y);
            bg_draw_list->AddImage(bg_texture_, p_min, p_max);
        }

        ImGui::Begin("##Home", nullptr, flags);

        ImVec2 text_size = ImGui::CalcTextSize("NEXUS");
        ImGui::SetCursorPos(ImVec2((viewport->Size.x - text_size.x) * 0.5f, viewport->Size.y * 0.35f));
        ImGui::TextUnformatted("NEXUS");

        ImGui::End();
    }

private:
    ImTextureID bg_texture_ = ImTextureID_Invalid;
    int bg_width_ = 0;
    int bg_height_ = 0;
};
