#include "engine/Scene.hpp"
#include "engine/Renderer.hpp"
#include <algorithm>

namespace engine {

Entity& Scene::createEntity(const std::string& name) {
    auto e = std::make_unique<Entity>(m_nextId++);
    e->setName(name);
    m_entities.push_back(std::move(e));
    return *m_entities.back();
}

void Scene::destroyEntity(EntityId id) {
    m_entities.erase(
        std::remove_if(m_entities.begin(), m_entities.end(),
                       [id](const std::unique_ptr<Entity>& e) {
                           return e->id() == id;
                       }),
        m_entities.end());
}

Entity* Scene::get(EntityId id) {
    for (auto& e : m_entities)
        if (e->id() == id) return e.get();
    return nullptr;
}

void Scene::forEach(const std::function<void(Entity&)>& fn) {
    for (auto& e : m_entities)
        if (e->active()) fn(*e);
}

void Scene::update(float dt) {
    // Integrate velocities first
    for (auto& e : m_entities) {
        if (!e->active()) continue;
        auto& v = e->velocity().value;
        if (v.x != 0.0f || v.y != 0.0f) {
            auto& t = e->transform();
            t.position.x += v.x * dt;
            t.position.y += v.y * dt;
        }
    }
    onUpdate(dt);
}

void Scene::render(Renderer& renderer) {
    for (auto& e : m_entities) {
        if (!e->active()) continue;
        const Sprite* s = e->sprite();
        if (!s) continue;
        const auto& t = e->transform();
        renderer.drawRect(t.position.x - s->width * 0.5f,
                          t.position.y - s->height * 0.5f,
                          s->width * t.scale.x,
                          s->height * t.scale.y,
                          {s->r, s->g, s->b, s->a});
    }
    onRender(renderer);
}

} // namespace engine
