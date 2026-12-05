cmake_minimum_required(VERSION 3.15)

project(VulkanPractice)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Vulkan REQUIRED)

file(GLOB SOURCES "src/*.cpp")

add_executable(VulkanPractice ${SOURCES})
target_link_libraries(VulkanPractice Vulkan::Vulkan)