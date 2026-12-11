#include "engine/Engine.hpp"
#include "engine/Input.hpp"
#include "engine/Physics.hpp"
#include "engine/Utils/Logger.hpp"
#include <thread>
#include <algorithm>

namespace engine {

Engine::Engine(const EngineConfig& config)
    : m_config(config), m_window(config.window) {
    m_renderer.setViewport(m_window.width(), m_window.height());
    LOG_INFO("Engine initialized (", m_window.width(), "x", m_window.height(), ")");
}

Engine::~Engine() {
    LOG_INFO("Engine shut down. Avg FPS: ", m_fps);
}

void Engine::setScene(std::unique_ptr<Scene> scene) {
    m_scene = std::move(scene);
    LOG_INFO("Scene set (", m_scene ? m_scene->entityCount() : 0, " entities at start)");
}

void Engine::run() {
    m_running = true;
    m_frameTimer.reset();
    m_fpsTimer.reset();

    // Headless stub runs a fixed number of frames so CI / Codespaces
    // terminals don't hang. Replace with `while (m_window.shouldClose() == false)`
    // once a real window backend is attached.
    int headlessFrames = 120;
    bool headless = true;

    while (m_running) {
        m_window.pollEvents();

        if (m_window.shouldClose()) break;

        if (headless) {
            if (--headlessFrames <= 0) {
                LOG_INFO("Headless run complete — exiting main loop.");
                break;
            }
        }

        frame();

        // Simple frame pacing for the stub loop
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    m_running = false;
}

void Engine::frame() {
    float dt = m_frameTimer.tick();
    // Clamp dt to avoid spiral-of-death after debugger pauses
    dt = std::min(dt, m_config.fixedDt * 5.0f);
    m_dt = dt;

    Input::instance().beginFrame();

    if (m_scene) m_scene->update(dt);
    if (m_config.enablePhysics && m_scene)
        Physics::step(*m_scene, dt, true);

    m_renderer.beginFrame();
    if (m_scene) m_scene->render(m_renderer);
    m_renderer.endFrame();

    // FPS counter (1s window)
    ++m_fpsFrames;
    if (m_fpsTimer.elapsed() >= 1.0f) {
        m_fps = static_cast<float>(m_fpsFrames) / m_fpsTimer.elapsed();
        m_fpsFrames = 0;
        m_fpsTimer.reset();
        LOG_DEBUG("FPS: ", m_fps, " | entities: ",
                  m_scene ? m_scene->entityCount() : 0,
                  " | draw calls: ", m_renderer.drawCalls());
    }
}

} // namespace engine
