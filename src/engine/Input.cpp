#include "engine/Input.hpp"

namespace engine {

Input& Input::instance() {
    static Input input;
    return input;
}

void Input::beginFrame() {
    m_prevKeys = m_keys;
    m_prevMouseButtons = m_mouseButtons;
}

void Input::setKey(Key key, bool pressed) {
    m_keys[static_cast<std::size_t>(key)] = pressed;
}

void Input::setMouseButton(int button, bool pressed) {
    if (button >= 0 && button < static_cast<int>(m_mouseButtons.size()))
        m_mouseButtons[static_cast<std::size_t>(button)] = pressed;
}

bool Input::isMouseDown(int button) const {
    if (button < 0 || button >= static_cast<int>(m_mouseButtons.size()))
        return false;
    return m_mouseButtons[static_cast<std::size_t>(button)];
}

} // namespace engine
