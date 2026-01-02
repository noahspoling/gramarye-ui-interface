#include "gramarye_ui/ui_provider.h"

void UIProvider_initialize(UIProvider* provider, void* memory, size_t memorySize, 
                           UIDimensions dimensions, UIErrorHandler* errorHandler) {
    if (provider && provider->vtable && provider->vtable->initialize) {
        provider->vtable->initialize(provider, memory, memorySize, dimensions, errorHandler);
    }
}

size_t UIProvider_get_memory_size(void) {
    extern size_t UIProviderRaylib_get_memory_size(void);
    return UIProviderRaylib_get_memory_size();
}

void UIProvider_shutdown(UIProvider* provider) {
    if (provider && provider->vtable && provider->vtable->shutdown) {
        provider->vtable->shutdown(provider);
    }
}

void UIProvider_begin_layout(UIProvider* provider) {
    if (provider && provider->vtable && provider->vtable->begin_layout) {
        provider->vtable->begin_layout(provider);
    }
}

UIRenderCommands UIProvider_end_layout(UIProvider* provider) {
    if (provider && provider->vtable && provider->vtable->end_layout) {
        return provider->vtable->end_layout(provider);
    }
    return (UIRenderCommands){.renderCommands = NULL};
}

void UIProvider_set_layout_dimensions(UIProvider* provider, UIDimensions dimensions) {
    if (provider && provider->vtable && provider->vtable->set_layout_dimensions) {
        provider->vtable->set_layout_dimensions(provider, dimensions);
    }
}

void UIProvider_set_pointer_state(UIProvider* provider, UIVector2 position, bool isDown) {
    if (provider && provider->vtable && provider->vtable->set_pointer_state) {
        provider->vtable->set_pointer_state(provider, position, isDown);
    }
}

bool UIProvider_is_pointer_over(UIProvider* provider, UIElementId elementId) {
    if (provider && provider->vtable && provider->vtable->is_pointer_over) {
        return provider->vtable->is_pointer_over(provider, elementId);
    }
    return false;
}

bool UIProvider_is_hovered(UIProvider* provider) {
    if (provider && provider->vtable && provider->vtable->is_hovered) {
        return provider->vtable->is_hovered(provider);
    }
    return false;
}

void UIProvider_render(UIProvider* provider, UIRenderCommands commands, UIFonts* fonts) {
    if (provider && provider->vtable && provider->vtable->render) {
        provider->vtable->render(provider, commands, fonts);
    }
}

void UIProvider_set_measure_text_function(UIProvider* provider, 
                                          UIMeasureTextFunction measureFn,
                                          void* userData) {
    if (provider && provider->vtable && provider->vtable->set_measure_text_function) {
        provider->vtable->set_measure_text_function(provider, measureFn, userData);
    }
}

