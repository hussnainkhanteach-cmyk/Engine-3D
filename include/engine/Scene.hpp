#pragma once
#include <functional>
#include <memory>
#include <vector>
#include "engine/Entity.hpp"

namespace engine {

class Renderer;

// A scene owns entities and runs update/draw passes.
class Scene {
public:
    using UpdateFn = std::function<void(Scene&, float dt)>;

    Scene() = default;
    virtual ~Scene() = default;

    // Returns a reference to the entity stored in the scene.
    // Note: references stay valid across createEntity calls; they dangle
    // after destroyEntity(id) for that entity.
    Entity& createEntity(const std::string& name = "");
    void destroyEntity(EntityId id);
    Entity* get(EntityId id); // nullptr if not found

    void forEach(const std::function<void(Entity&)>& fn);
    size_t entityCount() const { return m_entities.size(); }

    // User-overridable hooks
    virtual void onUpdate(float dt) { (void)dt; }
    virtual void onRender(Renderer& renderer) { (void)renderer; }

    void update(float dt);
    void render(Renderer& renderer);

private:
    std::vector<std::unique_ptr<Entity>> m_entities;
    EntityId m_nextId = 1;
};

} // namespace engine
