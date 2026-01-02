# gramarye-ui-interface

Abstract interface library for UI operations in the Gramarye game engine.

## Overview

gramarye-ui-interface provides backend-agnostic interfaces that can be implemented by different UI backends (e.g., Clay, ImGui, custom). This allows game libraries and systems to work with UI without depending on specific backend implementations.

## Features

- **UI Provider Interface**: Layout management, input handling, rendering
- **Abstract Types**: UIVector2, UIDimensions, UIColor, UIElementId
- **Layout Lifecycle**: Begin/end layout passes
- **Input Handling**: Pointer state, hover detection, pointer-over queries
- **Rendering**: Render command generation and execution

## Dependencies

- No external dependencies (pure interface library)
- No backend-specific code (Clay, raylib, etc.)
- No game-specific code

## Usage

### UI Provider Interface

```c
#include "gramarye_ui/ui_provider.h"

UIProvider* uiProvider = UIProviderRaylib_create();
size_t memorySize = UIProvider_get_memory_size();
void* memory = malloc(memorySize);

UIDimensions dimensions = {.width = 1600.0f, .height = 900.0f};
UIErrorHandler errorHandler = {.errorHandlerFunction = myErrorHandler, .userData = NULL};
UIProvider_initialize(uiProvider, memory, memorySize, dimensions, &errorHandler);

UIProvider_begin_layout(uiProvider);
// ... build UI ...
UIRenderCommands commands = UIProvider_end_layout(uiProvider);
UIProvider_render(uiProvider, commands, fonts);
```

## Integration

This library is designed to be used as a submodule in game projects. UI implementations (like gramarye-ui-raylib-implementation) implement the interfaces defined here.

