// Tiny assertion-based test runner (no external deps).
#include "engine/Math/Vec2.hpp"
#include "engine/Math/Vec3.hpp"
#include "engine/Math/Mat4.hpp"
#include "engine/Entity.hpp"
#include "engine/Scene.hpp"
#include "engine/Physics.hpp"
#include <cmath>
#include <cstdio>

static int g_passed = 0;
static int g_failed = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (cond) { ++g_passed; }                                       \
        else {                                                          \
            ++g_failed;                                                 \
            std::printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); \
        }                                                               \
    } while (0)

static bool nearEq(float a, float b, float eps = 1e-5f) {
    return std::fabs(a - b) < eps;
}

int main() {
    using namespace engine;

    // Vec2
    {
        Vec2 a{3, 4};
        CHECK(nearEq(a.length(), 5.0f));
        Vec2 n = a.normalized();
        CHECK(nearEq(n.length(), 1.0f));
        Vec2 b = a + Vec2{1, 1};
        CHECK(nearEq(b.x, 4) && nearEq(b.y, 5));
        CHECK(nearEq(Vec2{1, 2}.dot(Vec2{3, 4}), 11.0f));
    }

    // Vec3 cross product
    {
        Vec3 x{1, 0, 0}, y{0, 1, 0};
        Vec3 z = x.cross(y);
        CHECK(nearEq(z.x, 0) && nearEq(z.y, 0) && nearEq(z.z, 1));
    }

    // Mat4 identity * translate
    {
        Mat4 t = Mat4::translate({1, 2, 3});
        Mat4 r = Mat4::identity() * t;
        CHECK(nearEq(r.m[12], 1) && nearEq(r.m[13], 2) && nearEq(r.m[14], 3));
    }

    // Scene entity lifecycle
    {
        Scene s;
        Entity& e = s.createEntity("player");
        CHECK(e.valid());
        CHECK(s.entityCount() == 1);
        Entity* found = s.get(e.id()); CHECK(found && found->name() == "player");
        s.destroyEntity(e.id());
        CHECK(s.entityCount() == 0);
    }

    // Physics: gravity integrates velocity, ground clamps
    {
        Scene s;
        Entity& e = s.createEntity("fall");
        e.addCollider({10, 10, true});
        e.transform().position = {0, 100};

        Physics::step(s, 0.016f, true);
        CHECK(e.velocity().value.y > 0.0f); // gravity pulled down (+y)

        // Drop below ground → clamp to y where minY >= 0
        e.transform().position = {0, 5};
        e.velocity().value = {0, 500};
        Physics::step(s, 0.1f, false);
        CHECK(e.transform().position.y >= 10.0f - 1e-3f); // halfH = 10
    }

    // AABB overlap
    {
        Scene s;
        Entity& a = s.createEntity("a");
        Entity& b = s.createEntity("b");
        a.addCollider({10, 10, true});
        b.addCollider({10, 10, true});
        a.transform().position = {0, 0};
        b.transform().position = {15, 0}; // 15 < 20 → overlap
        CHECK(Physics::overlaps(a, b));
        b.transform().position = {25, 0}; // no overlap
        CHECK(!Physics::overlaps(a, b));
    }

    std::printf("\n%d passed, %d failed\n", g_passed, g_failed);
    return g_failed == 0 ? 0 : 1;
}
