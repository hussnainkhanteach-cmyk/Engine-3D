#include "engine/engine.hpp"

#include <cmath>
#include <iostream>

int main() {
    const engine::Vec3 xAxis{1.0f, 0.0f, 0.0f};
    const engine::Vec3 yAxis{0.0f, 1.0f, 0.0f};
    if (std::fabs(xAxis.cross(yAxis).z - 1.0f) > 0.0001f) return 1;

    const engine::Mesh cube = engine::Mesh::cube();
    if (cube.vertices.size() != 8 || cube.triangles.size() != 12) return 2;

    engine::FrameBuffer frame(32, 32);
    frame.clear({255, 0, 0});
    if (frame.width() != 32 || frame.height() != 32 || frame.pixels()[0] != 0xFF0000) return 3;

    engine::Scene scene;
    engine::Model model;
    model.mesh = engine::Mesh::cube();
    scene.models.push_back(model);
    engine::Camera camera;
    engine::Renderer renderer;
    renderer.render(scene, camera, frame);

    std::cout << "Engine-3D tests passed\n";
    return 0;
}
