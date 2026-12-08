```mermaid
flowchart TD
    SDL["SDL3: window and events"] -->|"events"| Input["Input"]
    SDL -->|"events"| UI["UI: Dear ImGui"]
    Input -->|"game input"| App["Application / scene logic"]
    UI -->|"commands"| App
    App -->|"forces and body updates"| Physics["Physics simulation"]
    Physics -->|"transforms and contacts"| App
    App -->|"scene and transforms"| Renderer["Vulkan renderer"]
    UI -->|"ImGui draw data"| Renderer
    App -->|"sound commands"| Audio["Audio"]
    Renderer -->|"present"| Screen["Window / display"]
    Audio -->|"audio output"| Speakers["Audio device"]
```