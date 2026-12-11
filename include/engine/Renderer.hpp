#pragma once
#include <cstdint>

namespace engine {

struct Color {
    uint8_t r = 0, g = 0, b = 0, a = 255;
};

// Draw commands are collected here and flushed by the backend
// (OpenGL / SDL renderer / software).
class Renderer {
public:
    Renderer() = default;
    ~Renderer() = default;

    void beginFrame(const Color& clearColor = {30, 30, 40, 255});
    void endFrame();

    void setViewport(uint32_t width, uint32_t height);
    void drawRect(float x, float y, float w, float h, const Color& color);
    void drawLine(float x0, float y0, float x1, float y1, const Color& color);

    uint32_t drawCalls() const { return m_drawCalls; }

private:
    uint32_t m_width = 0, m_height = 0;
    uint32_t m_drawCalls = 0;
    bool m_inFrame = false;
};

} // namespace engine
