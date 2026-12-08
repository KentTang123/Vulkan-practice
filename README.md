# Vulkan-practice

The application currently contains the SDL3 and Dear ImGui Vulkan example,
organized into:

- `src/app`: application lifecycle and frame loop.
- `src/platform`: SDL initialization and window handling.
- `src/renderer`: Vulkan setup, swapchain, and frame rendering.
- `src/ui`: Dear ImGui setup, event handling, and demo panels.

Audio, physics, and separate scene rendering are not implemented yet.
The renderer currently retains the example's `ImGui_ImplVulkanH_*` helpers.
The CMake project uses C++20.