#pragma once

#include <SDL3/SDL.h>

class Platform
{
public:
    Platform() = default;
    ~Platform();
    Platform(const Platform&) = delete;
    Platform& operator=(const Platform&) = delete;

    bool Initialize();
    SDL_Window* GetWindow() const { return window_; }
    float GetScale() const { return scale_; }
    bool IsCloseEvent(const SDL_Event& event) const;
    bool IsMinimized() const;

private:
    SDL_Window* window_ = nullptr;
    float scale_ = 1.0f;
    bool initialized_ = false;
};
