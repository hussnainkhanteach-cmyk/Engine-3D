#pragma once
#include <cstdint>
#include <string>
#include "engine/Math/Vec2.hpp"
#include "engine/Math/Vec3.hpp"

namespace engine {

using EntityId = uint32_t;
constexpr EntityId kInvalidEntity = 0;

struct Transform {
    Vec2 position{0.0f, 0.0f};
    Vec2 scale{1.0f, 1.0f};
    float rotationDeg = 0.0f;
};

struct Velocity {
    Vec2 value{0.0f, 0.0f};
};

struct Sprite {
    std::string texture;   // asset name or empty for solid color
    float width = 32.0f;
    float height = 32.0f;
    uint8_t r = 255, g = 255, b = 255, a = 255;
};

struct Collider {
    float halfW = 16.0f;
    float halfH = 16.0f;
    bool solid = true;
};

class Entity {
public:
    Entity() = default;
    explicit Entity(EntityId id) : m_id(id) {}

    EntityId id() const { return m_id; }
    bool valid() const { return m_id != kInvalidEntity; }

    const std::string& name() const { return m_name; }
    void setName(std::string name) { m_name = std::move(name); }

    Transform& transform() { return m_transform; }
    const Transform& transform() const { return m_transform; }
    Velocity& velocity() { return m_velocity; }
    const Velocity& velocity() const { return m_velocity; }
    Sprite* sprite() { return m_hasSprite ? &m_sprite : nullptr; }
    const Sprite* sprite() const { return m_hasSprite ? &m_sprite : nullptr; }
    Collider* collider() { return m_hasCollider ? &m_collider : nullptr; }
    const Collider* collider() const { return m_hasCollider ? &m_collider : nullptr; }

    void addSprite(Sprite s) { m_sprite = std::move(s); m_hasSprite = true; }
    void addCollider(Collider c) { m_collider = c; m_hasCollider = true; }

    bool active() const { return m_active; }
    void setActive(bool a) { m_active = a; }

private:
    EntityId m_id = kInvalidEntity;
    std::string m_name;
    Transform m_transform;
    Velocity m_velocity;
    Sprite m_sprite;
    Collider m_collider;
    bool m_hasSprite = false;
    bool m_hasCollider = false;
    bool m_active = true;
};

} // namespace engine
