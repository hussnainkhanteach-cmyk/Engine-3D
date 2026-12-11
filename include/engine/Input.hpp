#pragma once
#include <cstdint>
#include <cstddef>
#include <array>

namespace engine {

enum class Key : uint16_t {
    Unknown = 0,
    A, B, C, D, E, F, G, H, I, J, K, L, M,
    N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
    Num0, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9,
    Space, Enter, Escape, Tab, Backspace,
    Left, Right, Up, Down,
    LShift, RShift, LCtrl, RCtrl,
    Count
};

class Input {
public:
    // Called by Window each frame
    void beginFrame();
    void setKey(Key key, bool pressed);

    bool isKeyDown(Key key) const { return m_keys[static_cast<std::size_t>(key)]; }
    bool isKeyPressed(Key key) const {
        return m_keys[static_cast<std::size_t>(key)] && !m_prevKeys[static_cast<std::size_t>(key)];
    }
    bool isKeyReleased(Key key) const {
        return !m_keys[static_cast<std::size_t>(key)] && m_prevKeys[static_cast<std::size_t>(key)];
    }

    // Mouse (screen coords, origin top-left)
    void setMousePos(float x, float y) { m_mouseX = x; m_mouseY = y; }
    void setMouseButton(int button, bool pressed);
    float mouseX() const { return m_mouseX; }
    float mouseY() const { return m_mouseY; }
    bool isMouseDown(int button) const;

    static Input& instance();

private:
    Input() = default;
    std::array<bool, static_cast<std::size_t>(Key::Count)> m_keys{};
    std::array<bool, static_cast<std::size_t>(Key::Count)> m_prevKeys{};
    float m_mouseX = 0, m_mouseY = 0;
    std::array<bool, 3> m_mouseButtons{};
    std::array<bool, 3> m_prevMouseButtons{};
};

} // namespace engine
