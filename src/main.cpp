#include "Zancle/Graphics/GraphicsContext.hpp"

#include "Window.h"

int main() {
    // Must exist before any window or texture is created, and outlive all of them.
    auto graphicsContext = za::GraphicsContext::create().value();

    Window window;
    window.run();

    return 0;
}
