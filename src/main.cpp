#include "engine/Engine.hpp"
#include "engine/Utils/Logger.hpp"
#include <memory>

// Demo scene: a few falling entities with colliders.
class DemoScene : public engine::Scene {
public:
    void onUpdate(float dt) override {
        m_timer += dt;
        // Rotate & bob the first entity a bit
        forEach([&](engine::Entity& e) {
            if (e.name() == "hero") {
                e.transform().rotationDeg += 90.0f * dt;
                e.transform().position.x = 200.0f + std::sin(m_timer) * 50.0f;
            }
        });
    }

    void onRender(engine::Renderer& renderer) override {
        // Extra debug draw would go here
        (void)renderer;
    }

private:
    float m_timer = 0.0f;
};

int main() {
    using namespace engine;
    LOG_INFO("=== C++ Game Engine starting ===");

    EngineConfig config;
    config.window.title = "C++ Game Engine — Demo";
    config.window.width = 1280;
    config.window.height = 720;

    Engine engine(config);

    auto scene = std::make_unique<DemoScene>();

    Entity& hero = scene->createEntity("hero");
    hero.transform().position = {200.0f, 100.0f};
    hero.addSprite({"", 48.0f, 48.0f, 80, 200, 120, 255});
    hero.addCollider({24.0f, 24.0f, true});
    hero.velocity().value = {0.0f, 0.0f};

    for (int i = 0; i < 5; ++i) {
        Entity& box = scene->createEntity("box_" + std::to_string(i));
        box.transform().position = {400.0f + i * 80.0f, 50.0f + i * 30.0f};
        box.addSprite({"", 32.0f, 32.0f, 220, 120, 80, 255});
        box.addCollider({16.0f, 16.0f, true});
        box.velocity().value = {10.0f * (i % 2 ? 1 : -1), 0.0f};
    }

    LOG_INFO("Scene loaded with ", scene->entityCount(), " entities");
    engine.setScene(std::move(scene));

    engine.run();

    LOG_INFO("=== C++ Game Engine finished ===");
    return 0;
}
