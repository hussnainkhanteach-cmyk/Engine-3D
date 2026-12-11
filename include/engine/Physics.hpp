#pragma once
#include "engine/Scene.hpp"

namespace engine {

struct AABB {
    float minX, minY, maxX, maxY;

    static AABB fromCollider(const Transform& t, const Collider& c) {
        float cx = t.position.x, cy = t.position.y;
        float hw = c.halfW * t.scale.x, hh = c.halfH * t.scale.y;
        return {cx - hw, cy - hh, cx + hw, cy + hh};
    }

    bool intersects(const AABB& o) const {
        return minX < o.maxX && maxX > o.minX &&
               minY < o.maxY && maxY > o.minY;
    }
};

class Physics {
public:
    static constexpr float kGravity = 980.0f; // pixels/s^2

    // Integrate velocities, apply gravity, resolve solid collisions in a scene
    static void step(Scene& scene, float dt, bool applyGravity = true);

    // Simple entity-vs-entity overlap query
    static bool overlaps(Entity& a, Entity& b);
};

} // namespace engine
