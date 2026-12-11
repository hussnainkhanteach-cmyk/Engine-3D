# 🚀 GitHub Codespaces Commands — C++ Game Engine

Copy-paste blocks for setting up and running this project inside a GitHub Codespace.

---

## Option A — Create the full folder structure (paste in terminal)

```bash
mkdir -p cpp-game-engine/{include/engine/{Math,Utils},src/engine/Utils,examples,tests,assets/{textures,sounds,models},scripts,tools,.vscode,.devcontainer}
cd cpp-game-engine
```

Result:

```
cpp-game-engine/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── .devcontainer/devcontainer.json
├── .vscode/{settings,tasks,launch}.json
├── include/engine/
│   ├── Engine.hpp  Window.hpp  Renderer.hpp  Input.hpp  Audio.hpp
│   ├── Entity.hpp  Scene.hpp  Physics.hpp
│   ├── Math/{Vec2,Vec3,Mat4}.hpp
│   └── Utils/{Logger,Timer}.hpp
├── src/
│   ├── main.cpp
│   └── engine/*.cpp
├── examples/hello_window.cpp
├── tests/test_main.cpp
├── assets/{textures,sounds,models}/
├── scripts/{build.sh,run.sh,test.sh}
└── tools/
```

---

## Option B — Push this project to GitHub, then open in Codespaces

```bash
cd cpp-game-engine
git init
git add .
git commit -m "feat: C++ game engine starter"
git branch -M main
git remote add origin https://github.com/YOUR_USERNAME/YOUR_REPO.git
git push -u origin main
```

Then on GitHub: repo → **Code** → **Codespaces** → **Create codespace on main**.

The `.devcontainer/devcontainer.json` auto-installs CMake + builds on first open.

---

## Build & Run (inside Codespace terminal)

```bash
chmod +x scripts/*.sh
./scripts/build.sh      # cmake configure + build (Debug)
./scripts/run.sh        # run the game
./scripts/test.sh       # run unit tests via ctest
```

### Manual equivalent

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
./build/game_engine     # main demo
./build/hello_window    # minimal example
ctest --test-dir build --output-on-failure
```

### VS Code (inside Codespaces)

- **Ctrl+Shift+B** → Build (default task)
- **F5** → Debug Game Engine
- Terminal menu → Run Task → Run / Clean

---

## Add real window support (SDL2)

```bash
sudo apt-get update
sudo apt-get install -y libsdl2-dev
```

Then implement the SDL2 backend in `src/engine/Window.cpp`
(the `#ifdef ENGINE_WITH_SDL` section) and add to `CMakeLists.txt`:

```cmake
find_package(SDL2 REQUIRED)
target_compile_definitions(engine PUBLIC ENGINE_WITH_SDL)
target_link_libraries(engine PUBLIC SDL2::SDL2)
```

---

## Git hygiene

```bash
git status          # check what changed
git add -A
git commit -m "update: describe change"
git push
```

`build/` is already ignored via `.gitignore`.
