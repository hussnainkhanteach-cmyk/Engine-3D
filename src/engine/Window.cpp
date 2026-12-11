#include "engine/Window.hpp"
#include "engine/Utils/Logger.hpp"

// Headless stub implementation. When SDL2 is available, compile with
// -DENGINE_WITH_SDL and link SDL2 to get a real window (see README).
#ifndef ENGINE_WITH_SDL

namespace engine {

Window::Window(const WindowProps& props) : m_props(props) {
    LOG_INFO("Window created (headless stub): '", m_props.title, "' ",
             m_props.width, "x", m_props.height);
    LOG_INFO("Tip: install SDL2 and define ENGINE_WITH_SDL for a real window.");
}

Window::~Window() {
    LOG_DEBUG("Window destroyed: '", m_props.title, "'");
}

void Window::pollEvents() {
    // Headless: no OS events. Callers may close programmatically.
}

} // namespace engine

#else
// SDL2 backend would go here (SDL_CreateWindow, SDL_PollEvent, ...).
#error "ENGINE_WITH_SDL backend not yet implemented — see README.md"
#endif
