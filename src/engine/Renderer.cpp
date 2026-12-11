#include "engine/Renderer.hpp"
#include "engine/Utils/Logger.hpp"

namespace engine {

void Renderer::beginFrame(const Color& clearColor) {
    (void)clearColor;
    m_inFrame = true;
    m_drawCalls = 0;
}

void Renderer::endFrame() {
    if (!m_inFrame) {
        LOG_WARN("Renderer::endFrame() called without beginFrame()");
        return;
    }
    m_inFrame = false;
    // Swap buffers would happen here with a real graphics API.
}

void Renderer::setViewport(uint32_t width, uint32_t height) {
    m_width = width;
    m_height = height;
}

void Renderer::drawRect(float x, float y, float w, float h, const Color& color) {
    (void)x; (void)y; (void)w; (void)h; (void)color;
    if (!m_inFrame) return;
    ++m_drawCalls;
    // Queue a quad for the backend to flush at endFrame().
}

void Renderer::drawLine(float x0, float y0, float x1, float y1, const Color& color) {
    (void)x0; (void)y0; (void)x1; (void)y1; (void)color;
    if (!m_inFrame) return;
    ++m_drawCalls;
}

} // namespace engine
