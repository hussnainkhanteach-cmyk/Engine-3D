#include "engine/engine.hpp"

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <thread>

namespace {

bool isKeyDown(const char* keyStates, KeySym keySym, Display* display) {
    const KeyCode code = XKeysymToKeycode(display, keySym);
    return code != 0 && (keyStates[code / 8] & (1 << (code % 8))) != 0;
}

}

int main() {
    Display* display = XOpenDisplay(nullptr);
    if (!display) {
        std::fprintf(stderr, "Engine-3D requires an X11 display.\n");
        return 1;
    }

    const int screen = DefaultScreen(display);
    const unsigned int width = 960;
    const unsigned int height = 600;
    Window window = XCreateSimpleWindow(display, RootWindow(display, screen),
                                        100, 100, width, height, 1,
                                        BlackPixel(display, screen),
                                        BlackPixel(display, screen));
    XStoreName(display, window, "Engine-3D");
    XSelectInput(display, window, ExposureMask | KeyPressMask | KeyReleaseMask);
    XMapWindow(display, window);

    GC graphics = XCreateGC(display, window, 0, nullptr);
    XImage* image = XCreateImage(display, DefaultVisual(display, screen),
                                 24, ZPixmap, 0, nullptr, width, height, 32, 0);
    engine::FrameBuffer framebuffer(static_cast<int>(width), static_cast<int>(height));
    image->data = reinterpret_cast<char*>(framebuffer.pixels());

    engine::Scene scene;
    engine::Model cube;
    cube.mesh = engine::Mesh::cube(1.2f);
    cube.transform = engine::Mat4::translation({0.0f, 1.0f, 0.0f});
    cube.color = {58, 181, 224};
    scene.models.push_back(cube);

    engine::Model cubeTwo;
    cubeTwo.mesh = engine::Mesh::cube(0.7f);
    cubeTwo.transform = engine::Mat4::translation({-2.5f, 0.35f, -1.5f});
    cubeTwo.color = {245, 166, 35};
    scene.models.push_back(cubeTwo);

    engine::Model ground;
    ground.mesh = engine::Mesh::plane(16.0f, 16);
    ground.transform = engine::Mat4::translation({0.0f, -0.02f, 0.0f});
    ground.color = {55, 74, 86};
    scene.models.push_back(ground);

    engine::Camera camera;
    engine::Renderer renderer;
    char keyStates[32]{};
    bool running = true;
    auto previousTime = std::chrono::steady_clock::now();

    while (running) {
        while (XPending(display)) {
            XEvent event;
            XNextEvent(display, &event);
            if (event.type == KeyPress) {
                const KeySym key = XLookupKeysym(&event.xkey, 0);
                if (key == XK_Escape) running = false;
                if (key == XK_r) {
                    camera = engine::Camera{};
                }
                const KeyCode code = event.xkey.keycode;
                keyStates[code / 8] |= (1 << (code % 8));
            } else if (event.type == KeyRelease) {
                const KeyCode code = event.xkey.keycode;
                keyStates[code / 8] &= static_cast<char>(~(1 << (code % 8)));
            } else if (event.type == DestroyNotify) {
                running = false;
            }
        }

        const auto now = std::chrono::steady_clock::now();
        const float deltaSeconds = std::chrono::duration<float>(now - previousTime).count();
        previousTime = now;

        const float moveSpeed = 4.0f * std::min(deltaSeconds, 0.05f);
        const engine::Vec3 forward = camera.forward();
        engine::Vec3 right{-forward.z, 0.0f, forward.x};
        if (isKeyDown(keyStates, XK_w, display)) camera.position += forward * moveSpeed;
        if (isKeyDown(keyStates, XK_s, display)) camera.position += forward * -moveSpeed;
        if (isKeyDown(keyStates, XK_d, display)) camera.position += right * moveSpeed;
        if (isKeyDown(keyStates, XK_a, display)) camera.position += right * -moveSpeed;
        if (isKeyDown(keyStates, XK_Left, display)) camera.yaw -= 1.5f * moveSpeed;
        if (isKeyDown(keyStates, XK_Right, display)) camera.yaw += 1.5f * moveSpeed;
        if (isKeyDown(keyStates, XK_Up, display)) camera.pitch = std::min(1.45f, camera.pitch + 1.5f * moveSpeed);
        if (isKeyDown(keyStates, XK_Down, display)) camera.pitch = std::max(-1.45f, camera.pitch - 1.5f * moveSpeed);

        scene.models[0].transform =
            engine::Mat4::translation({0.0f, 1.0f, 0.0f}) *
            engine::Mat4::rotationY(std::fmod(static_cast<float>(now.time_since_epoch().count()) * 0.00000000008f, 6.2831853f));
        scene.models[1].transform =
            engine::Mat4::translation({-2.5f, 0.35f, -1.5f}) *
            engine::Mat4::rotationX(static_cast<float>(now.time_since_epoch().count()) * 0.00000000003f);

        renderer.render(scene, camera, framebuffer);
        XPutImage(display, window, graphics, image, 0, 0, 0, 0, width, height);
        XFlush(display);
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    image->data = nullptr;
    XDestroyImage(image);
    XFreeGC(display, graphics);
    XDestroyWindow(display, window);
    XCloseDisplay(display);
    return 0;
}
