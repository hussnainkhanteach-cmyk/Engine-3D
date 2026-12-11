# Engine-3D
# Engine-3D

A small 3D game-engine foundation written in C++17. It includes:

- Vector and matrix math
- Perspective camera and look-at transforms
- Meshes and scene models
- A CPU triangle rasterizer with depth testing
- Lambert-style directional lighting
- A native X11 demo window with keyboard movement

## Build

Requires a C++17 compiler and X11 development headers/libraries.

```sh
make
make test
make run
```

## Controls

- `W` / `S`: move forward and backward
- `A` / `D`: move left and right
- Arrow keys: look around
- `R`: reset the camera
- `Escape`: exit