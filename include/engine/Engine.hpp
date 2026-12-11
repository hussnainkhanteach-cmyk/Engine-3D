#pragma once
#include <memory>
#include <string>
#include "engine/Window.hpp"
#include "engine/Renderer.hpp"
#include "engine/Scene.hpp"
#include "engine/Utils/Timer.hpp"

namespace engine {

struct EngineConfig {
    WindowProps window;
    bool enablePhysics = true;
    float fixedDt = 1.0f / 60.0f;
};

// Top-level engine: owns window, renderer, active scene, main loop.
class Engine {
public:
    explicit Engine(const EngineConfig& config = {});
    ~Engine();

    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    // Blocks until window closes. Calls scene update/render each frame.
    void run();

    void setScene(std::unique_ptr<Scene> scene);
    Scene* scene() { return m_scene.get(); }

    Window& window() { return m_window; }
    Renderer& renderer() { return m_renderer; }

    bool isRunning() const { return m_running; }
    void quit() { m_running = false; }

    float deltaTime() const { return m_dt; }
    float fps() const { return m_fps; }

private:
    void frame();

    EngineConfig m_config;
    Window m_window;
    Renderer m_renderer;
    std::unique_ptr<Scene> m_scene;
    Timer m_frameTimer;
    Timer m_fpsTimer;
    bool m_running = false;
    float m_dt = 0.0f;
    float m_fps = 0.0f;
    int m_fpsFrames = 0;
};

} // namespace engine
