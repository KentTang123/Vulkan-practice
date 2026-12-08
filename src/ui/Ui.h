#pragma once

#include "imgui.h"
#include <SDL3/SDL.h>

class VulkanRenderer;

class Ui
{
public:
    Ui() = default;
    ~Ui();
    Ui(const Ui&) = delete;
    Ui& operator=(const Ui&) = delete;

    bool Initialize(SDL_Window* window, float scale, const VulkanRenderer& renderer);
    void ProcessEvent(const SDL_Event& event);
    void BuildFrame();
    void RenderPlatformWindows();
    ImDrawData* GetDrawData() const;
    const ImVec4& GetClearColor() const { return clear_color_; }

private:
    bool context_initialized_ = false;
    bool platform_initialized_ = false;
    bool renderer_initialized_ = false;
    bool show_demo_window_ = true;
    bool show_another_window_ = false;
    float slider_ = 0.0f;
    int counter_ = 0;
    ImVec4 clear_color_ = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
};
