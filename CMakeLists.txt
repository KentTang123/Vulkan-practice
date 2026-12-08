cmake_minimum_required(VERSION 3.15)

project(VulkanPractice)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(VULKAN_INCLUDE_DIR "$ENV{VULKAN_SDK}/include")
set(VULKAN_LIBRARY_DIR "$ENV{VULKAN_SDK}/Lib")

message(STATUS "Configuring VulkanPractice sources")
add_subdirectory(src)

add_executable(VulkanPractice ${VULKAN_PRACTICE_SOURCES})

add_library(imgui STATIC 
  "ext/imgui/imgui_demo.cpp"
  "ext/imgui/imgui.cpp"
  "ext/imgui/imgui_draw.cpp"
  "ext/imgui/imgui_tables.cpp"
  "ext/imgui/imgui_widgets.cpp"
  "ext/imgui/backends/imgui_impl_vulkan.cpp"
  "ext/imgui/backends/imgui_impl_sdl3.cpp"
)
target_include_directories(imgui PUBLIC 
  "ext/imgui" 
  "ext/imgui/backends"
  ${VULKAN_INCLUDE_DIR}
)
target_link_libraries(imgui PUBLIC 
  ${VULKAN_LIBRARY_DIR}/vulkan-1.lib
  ${VULKAN_LIBRARY_DIR}/SDL3.lib
)

target_link_libraries(VulkanPractice imgui)


