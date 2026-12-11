#include "engine/Physics.hpp"

namespace engine {

void Physics::step(Scene& scene, float dt, bool applyGravity) {
    if (dt <= 0.0f) return;

    scene.forEach([&](Entity& e) {
        if (!e.collider()) return;

        auto& vel = e.velocity().value;
        if (applyGravity)
            vel.y += kGravity * dt;

        auto& t = e.transform();
        t.position.x += vel.x * dt;
        t.position.y += vel.y * dt;

        // Ground clamp at y=0 (simple 2D platformer default)
        AABB box = AABB::fromCollider(t, *e.collider());
        if (box.minY < 0.0f) {
            t.position.y += -box.minY;
            if (vel.y < 0.0f) vel.y = 0.0f;
        }
    });
}

bool Physics::overlaps(Entity& a, Entity& b) {
    if (!a.collider() || !b.collider()) return false;
    AABB aa = AABB::fromCollider(a.transform(), *a.collider());
    AABB bb = AABB::fromCollider(b.transform(), *b.collider());
    return aa.intersects(bb);
}

} // namespace engine
