#include "Ui.h"

#include "../renderer/VulkanRenderer.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_vulkan.h"
#include <stdio.h>

bool Ui::Initialize(SDL_Window* window, float scale, const VulkanRenderer& renderer)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    context_initialized_ = true;
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;
    style.ScaleAllSizes(scale);
    style.FontScaleDpi = scale;
    io.ConfigDpiScaleFonts = true;
    io.ConfigDpiScaleViewports = true;
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        style.WindowRounding = 0.0f;
        style.Colors[ImGuiCol_WindowBg].w = 1.0f;
    }

    if (!ImGui_ImplSDL3_InitForVulkan(window))
    {
        fprintf(stderr, "Failed to initialize the ImGui SDL3 backend.\n");
        return false;
    }
    platform_initialized_ = true;
    ImGui_ImplVulkan_InitInfo init_info = renderer.GetImGuiInitInfo();
    if (!ImGui_ImplVulkan_Init(&init_info))
    {
        fprintf(stderr, "Failed to initialize the ImGui Vulkan backend.\n");
        return false;
    }
    renderer_initialized_ = true;
    return true;
}

Ui::~Ui()
{
    if (renderer_initialized_)
        ImGui_ImplVulkan_Shutdown();
    if (platform_initialized_)
        ImGui_ImplSDL3_Shutdown();
    if (context_initialized_)
        ImGui::DestroyContext();
}

void Ui::ProcessEvent(const SDL_Event& event)
{
    ImGui_ImplSDL3_ProcessEvent(&event);
}

void Ui::BuildFrame()
{
    ImGui_ImplVulkan_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    if (show_demo_window_)
        ImGui::ShowDemoWindow(&show_demo_window_);

    ImGui::Begin("Hello, world!");
    ImGui::Text("This is some useful text.");
    ImGui::Checkbox("Demo Window", &show_demo_window_);
    ImGui::Checkbox("Another Window", &show_another_window_);
    ImGui::SliderFloat("float", &slider_, 0.0f, 1.0f);
    ImGui::ColorEdit3("clear color", &clear_color_.x);
    if (ImGui::Button("Button"))
        counter_++;
    ImGui::SameLine();
    ImGui::Text("counter = %d", counter_);
    ImGuiIO& io = ImGui::GetIO();
    ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
    ImGui::End();

    if (show_another_window_)
    {
        ImGui::Begin("Another Window", &show_another_window_);
        ImGui::Text("Hello from another window!");
        if (ImGui::Button("Close Me"))
            show_another_window_ = false;
        ImGui::End();
    }
    ImGui::Render();
}

ImDrawData* Ui::GetDrawData() const
{
    return ImGui::GetDrawData();
}

void Ui::RenderPlatformWindows()
{
    if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
    }
}
