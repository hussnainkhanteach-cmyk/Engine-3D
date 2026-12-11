# C++ Game Engine

A clean, modern C++17 game engine starter for GitHub Codespaces.

## Structure

```
cpp-game-engine/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── .devcontainer/devcontainer.json   # Codespaces setup
├── .vscode/                          # VS Code tasks / debug
│   ├── settings.json
│   ├── tasks.json
│   └── launch.json
├── include/engine/                   # Public headers
│   ├── Engine.hpp
│   ├── Window.hpp
│   ├── Renderer.hpp
│   ├── Input.hpp
│   ├── Audio.hpp
│   ├── Entity.hpp
│   ├── Scene.hpp
│   ├── Physics.hpp
│   ├── Math/Vec2.hpp, Vec3.hpp, Mat4.hpp
│   └── Utils/Logger.hpp, Timer.hpp
├── src/                              # Implementations
│   ├── main.cpp
│   └── engine/*.cpp
├── examples/hello_window.cpp
├── tests/test_main.cpp
├── assets/{textures,sounds,models}/
├── scripts/{build.sh,run.sh}
└── tools/
```

## Quick Start in GitHub Codespaces

1. Open your repo in Codespaces (green button → New codespace)
2. Open Terminal → New Terminal
3. Run:

```bash
chmod +x scripts/*.sh
./scripts/build.sh
./scripts/run.sh
```

Or manually:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
./build/game_engine
```

## Build & Run Commands

| Task | Command |
|------|---------|
| Configure | `cmake -B build` |
| Build | `cmake --build build -j` |
| Run | `./build/game_engine` |
| Run example | `./build/hello_window` |
| Tests | `ctest --test-dir build --output-on-failure` |
| Clean | `rm -rf build` |

## Next Steps

- Add SDL2 / GLFW for real window + rendering:
  `sudo apt-get install libsdl2-dev` (Codespaces)
- Put game assets in `assets/`
- Add your game code in `src/` or a new `game/` folder
