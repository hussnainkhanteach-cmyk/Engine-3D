#include "engine/Engine.hpp"
#include "engine/Utils/Logger.hpp"
#include <memory>

// Minimal example: open a window, run a few frames, quit.
int main() {
    using namespace engine;

    EngineConfig config;
    config.window.title = "Hello, Window!";
    config.window.width = 800;
    config.window.height = 600;

    Engine engine(config);

    auto scene = std::make_unique<Scene>();
    Entity& dot = scene->createEntity("dot");
    dot.transform().position = {400.0f, 300.0f};
    dot.addSprite({"", 16.0f, 16.0f, 255, 220, 50, 255});

    engine.setScene(std::move(scene));
    engine.run();

    LOG_INFO("hello_window example done.");
    return 0;
}
