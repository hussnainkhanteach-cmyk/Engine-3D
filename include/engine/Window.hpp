#pragma once
#include <string>
#include <cstdint>

namespace engine {

struct WindowProps {
    std::string title = "Game Engine";
    uint32_t width = 1280;
    uint32_t height = 720;
    bool resizable = true;
};

// Cross-platform window abstraction.
// Backed by SDL2 when ENGINE_WITH_SDL is defined, otherwise a headless stub.
class Window {
public:
    explicit Window(const WindowProps& props = {});
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    void pollEvents();
    bool shouldClose() const { return m_shouldClose; }
    void requestClose() { m_shouldClose = true; }

    uint32_t width() const { return m_props.width; }
    uint32_t height() const { return m_props.height; }
    const std::string& title() const { return m_props.title; }

    void* nativeHandle() const { return m_nativeHandle; }

private:
    WindowProps m_props;
    bool m_shouldClose = false;
    void* m_nativeHandle = nullptr;
};

} // namespace engine
