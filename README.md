Sourcecraft — C++ prototype (SDL2 + OpenGL)

This workspace contains an initial C++ prototype of Sourcecraft using SDL2 and OpenGL. It provides a basic window, a simple main menu UI, and a state machine (Main Menu, Create World, Select World, Loading).

Build (Linux):

```bash
sudo apt update
sudo apt install -y build-essential cmake pkg-config libsdl2-dev libsdl2-ttf-dev libglu1-mesa-dev libgl1-mesa-dev
mkdir -p build && cd build
cmake -DBUILD_LINUX=ON -DBUILD_WINDOWS=OFF ..
cmake --build . -- -j$(nproc)
./sourcecraft
```

Build (Windows):

```powershell
mkdir build
cd build
cmake -DBUILD_WINDOWS=ON -DBUILD_LINUX=OFF ..
cmake --build . --config Release
.\sourcecraft.exe
```

> Note: macOS is not supported.

What I implemented so far:
- CMake build file
- Minimal SDL2 + OpenGL app with state machine
- Simple visual placeholders for menu screens

Next steps (I can continue):
- Replace placeholder UI with real text rendering (SDL_ttf)
- Implement world/chunk system, block renderer, and textures
- Add input, player camera, basic physics and block interaction
- Create save/load for worlds and a create-world dialog

Tell me which features you want prioritized next (renderer, world format, or UI polish). 
# Sourcecraft
Sourcecraft is an open source alternative for minecraft
