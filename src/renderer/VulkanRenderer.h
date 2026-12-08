#pragma once

#include "imgui.h"
#include "imgui_impl_vulkan.h"
#include <SDL3/SDL.h>

class VulkanRenderer
{
public:
    VulkanRenderer() = default;
    ~VulkanRenderer();
    VulkanRenderer(const VulkanRenderer&) = delete;
    VulkanRenderer& operator=(const VulkanRenderer&) = delete;

    bool Initialize(SDL_Window* window);
    ImGui_ImplVulkan_InitInfo GetImGuiInitInfo() const;
    void ResizeIfNeeded(SDL_Window* window);
    void Render(ImDrawData* draw_data, const ImVec4& clear_color);
    void Present();
    void WaitIdle() const;

private:
    void SetupVulkan(ImVector<const char*> instance_extensions);
    void SetupVulkanWindow(ImGui_ImplVulkanH_Window* wd, VkSurfaceKHR surface, int width, int height);
    void CleanupVulkan();
    void CleanupVulkanWindow(ImGui_ImplVulkanH_Window* wd);
    void FrameRender(ImGui_ImplVulkanH_Window* wd, ImDrawData* draw_data);
    void FramePresent(ImGui_ImplVulkanH_Window* wd);

    VkAllocationCallbacks* g_Allocator = nullptr;
    VkInstance g_Instance = VK_NULL_HANDLE;
    VkPhysicalDevice g_PhysicalDevice = VK_NULL_HANDLE;
    VkDevice g_Device = VK_NULL_HANDLE;
    uint32_t g_QueueFamily = (uint32_t)-1;
    VkQueue g_Queue = VK_NULL_HANDLE;
    VkPipelineCache g_PipelineCache = VK_NULL_HANDLE;
    VkDescriptorPool g_DescriptorPool = VK_NULL_HANDLE;
#ifdef _DEBUG
    VkDebugReportCallbackEXT g_DebugReport = VK_NULL_HANDLE;
#endif
    ImGui_ImplVulkanH_Window g_MainWindowData;
    uint32_t g_MinImageCount = 2;
    bool g_SwapChainRebuild = false;
};
