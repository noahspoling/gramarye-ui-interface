#ifndef UI_PROVIDER_H
#define UI_PROVIDER_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct UIProvider UIProvider;

typedef struct {
    float x, y;
} UIVector2;

typedef struct {
    float width, height;
} UIDimensions;

typedef struct {
    float r, g, b, a;
} UIColor;

typedef struct {
    uint32_t id;
} UIElementId;

typedef struct {
    void* renderCommands;
} UIRenderCommands;

typedef struct {
    void* fonts;
    int fontCount;
} UIFonts;

typedef struct {
    void (*errorHandlerFunction)(void* errorData);
    void* userData;
} UIErrorHandler;

typedef UIDimensions (*UIMeasureTextFunction)(void* text, void* config, void* userData);

typedef struct UIProviderVTable {
    void (*initialize)(UIProvider* provider, void* memory, size_t memorySize, 
                      UIDimensions dimensions, UIErrorHandler* errorHandler);
    size_t (*get_memory_size)(void);
    void (*shutdown)(UIProvider* provider);
    
    void (*begin_layout)(UIProvider* provider);
    UIRenderCommands (*end_layout)(UIProvider* provider);
    void (*set_layout_dimensions)(UIProvider* provider, UIDimensions dimensions);
    
    void (*set_pointer_state)(UIProvider* provider, UIVector2 position, bool isDown);
    bool (*is_pointer_over)(UIProvider* provider, UIElementId elementId);
    bool (*is_hovered)(UIProvider* provider);
    
    void (*render)(UIProvider* provider, UIRenderCommands commands, UIFonts* fonts);
    
    void (*set_measure_text_function)(UIProvider* provider, 
                                      UIMeasureTextFunction measureFn,
                                      void* userData);
} UIProviderVTable;

struct UIProvider {
    const UIProviderVTable* vtable;
    void* backendData;
};

void UIProvider_initialize(UIProvider* provider, void* memory, size_t memorySize, 
                           UIDimensions dimensions, UIErrorHandler* errorHandler);
size_t UIProvider_get_memory_size(void);
void UIProvider_shutdown(UIProvider* provider);

void UIProvider_begin_layout(UIProvider* provider);
UIRenderCommands UIProvider_end_layout(UIProvider* provider);
void UIProvider_set_layout_dimensions(UIProvider* provider, UIDimensions dimensions);

void UIProvider_set_pointer_state(UIProvider* provider, UIVector2 position, bool isDown);
bool UIProvider_is_pointer_over(UIProvider* provider, UIElementId elementId);
bool UIProvider_is_hovered(UIProvider* provider);

void UIProvider_render(UIProvider* provider, UIRenderCommands commands, UIFonts* fonts);

void UIProvider_set_measure_text_function(UIProvider* provider, 
                                          UIMeasureTextFunction measureFn,
                                          void* userData);

#endif // UI_PROVIDER_H

