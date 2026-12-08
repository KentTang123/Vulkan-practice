#include "Application.h"

#include "../platform/Platform.h"
#include "../renderer/VulkanRenderer.h"
#include "../ui/Ui.h"

int Application::Run()
{
    Platform platform;
    if (!platform.Initialize())
        return 1;

    VulkanRenderer renderer;
    if (!renderer.Initialize(platform.GetWindow()))
        return 1;

    Ui ui;
    if (!ui.Initialize(platform.GetWindow(), platform.GetScale(), renderer))
        return 1;

    bool done = false;
    while (!done)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            ui.ProcessEvent(event);
            if (platform.IsCloseEvent(event))
                done = true;
        }

        if (platform.IsMinimized())
        {
            SDL_Delay(10);
            continue;
        }

        renderer.ResizeIfNeeded(platform.GetWindow());
        ui.BuildFrame();
        ImDrawData* draw_data = ui.GetDrawData();
        const bool main_is_minimized = draw_data->DisplaySize.x <= 0.0f || draw_data->DisplaySize.y <= 0.0f;
        if (!main_is_minimized)
            renderer.Render(draw_data, ui.GetClearColor());
        ui.RenderPlatformWindows();
        if (!main_is_minimized)
            renderer.Present();
    }
    renderer.WaitIdle();
    return 0;
}
