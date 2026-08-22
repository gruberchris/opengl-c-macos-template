# OpenGL C macOS Template

A production-ready C23 template for OpenGL game development, including macOS support. Designed for 2D, 2.5D, and 3D projects with disciplined resource ownership and clean architecture.

![OpenGL Version](https://img.shields.io/badge/OpenGL-4.1-blue)
![C Standard](https://img.shields.io/badge/C-23-orange)
![License](https://img.shields.io/badge/license-MIT-green)

## Features

- **Modern C23** with explicit, disciplined resource ownership
- **Cross-platform**: macOS (arm64), Linux (amd64, X11 and Wayland selected at runtime), and Windows (amd64)
- **OpenGL 4.1 core profile** — the highest version macOS supports
- **CMake build system** with minimal configuration
- **Versatile**: Supports 2D, 2.5D, and 3D graphics
- **Core libraries included**: GLFW (windowing), cglm (math), GLAD (loader), STB_image (textures)
- **CI included**: A GitHub Actions workflow builds macOS, Linux, and Windows automatically — it carries over into projects minted from this template
- **Working demo**: Rotating colored 3D cube with game loop

> **Note:** This is **not a macOS-only project template**. It is a cross-platform template (macOS, Linux, Windows) that constrains OpenGL to **4.1 core** — the highest version macOS supports — so the same code runs on all three platforms (OpenGL is deprecated on macOS but still works). If you don't need macOS, use the companion [opengl-c-template](https://github.com/gruberchris/opengl-c-template), which targets OpenGL 4.6.

## 🎯 Explicit Resource Ownership

C has no destructors, so this template makes resource ownership explicit and disciplined. Every module that owns a GPU resource comes as an `Init`/`Destroy` pair:

```c
// Acquire: every successful Init/Create...
Shader shader;
if (!ShaderInit(&shader, "shaders/basic.vert", "shaders/basic.frag")) {
    // Init reports failure instead of throwing — handle it at the call site
}
Mesh cube = MeshCreateCube();

// ... use the resources ...

// Release: ...is paired with exactly one Destroy, in reverse order
MeshDestroy(&cube);
ShaderDestroy(&shader);
```

The conventions that keep this leak-free:

- **Init returns `bool`** — failure is a return value you check, never a half-constructed object
- **Destroy zeroes the struct** — double-Destroy is harmless, and a zeroed handle is visibly dead
- **Ownership is local** — whoever calls Init calls Destroy; nothing frees behind your back
- **GL objects are released before `glfwTerminate()`** — see the bottom of `main.c`

## 📁 Code Organization Through Encapsulation

This template demonstrates clean separation of concerns:

- **Shader module**: Handles reading shader files, compiling, linking, and setting uniforms
- **Mesh module**: Manages VAO/VBO/EBO and provides a simple `MeshDraw()`
- **Texture module**: Loads images using STB_image and handles OpenGL texture objects
- **Camera module**: Manages View and Projection matrices with support for both Perspective (3D) and Orthographic (2D) modes

Each module is a plain struct plus functions that operate on it — no hidden state, no allocation unless documented.

## Quick Start

### Dependencies

**Required:**
- C23 compiler (current Xcode / Command Line Tools on macOS, GCC 14+, Clang 18+, or current Visual Studio 2022 — MSVC builds with `/std:clatest` since it has no dedicated C23 flag yet)
- CMake 3.25+
- A GPU/driver with OpenGL 4.1 core profile support (any Mac, Mesa, NVIDIA, or Windows driver from the last decade)

**Install system packages:**

```bash
# macOS
xcode-select --install   # Command Line Tools (compiler)
brew install cmake

# Linux (Ubuntu/Debian) — X11 and Wayland backends
# gcc-14 is the minimum GCC with C23 support (Ubuntu 24.04 defaults to GCC 13)
sudo apt-get install build-essential gcc-14 cmake xorg-dev \
    libwayland-dev libxkbcommon-dev libgl1-mesa-dev
export CC=gcc-14   # before running cmake, if gcc-14 is not your default

# Windows
# Install Visual Studio 2022 with C++ Desktop Development (includes the C compiler)
# Install CMake from cmake.org
```

### Building

```bash
# Clone with submodules (important!)
git clone --recursive https://github.com/yourusername/opengl-c-macos-template.git
cd opengl-c-macos-template

# Build
mkdir build && cd build
cmake ..
cmake --build .

# Run demo (from the build directory — shaders are copied there)
./demo                # macOS/Linux
.\Debug\demo.exe      # Windows (or .\Release\demo.exe)
```

**Demo Controls:**
- `CTRL+Q` or `ESC`: Quit
- Window resize: Automatically adjusts viewport

## Using This Template

### For 3D Games
Use the default perspective camera setup:
```c
Camera camera;
CameraInit(&camera, 45.0f, aspectRatio, 0.1f, 100.0f);
CameraSetPosition(&camera, (vec3){0.0f, 2.0f, 5.0f});
Mesh cube = MeshCreateCube();
```

### For 2D Games
Switch to orthographic projection:
```c
Camera camera;
CameraInit(&camera, 45.0f, aspectRatio, 0.1f, 100.0f);
CameraSetOrthographic(&camera, -10.0f, 10.0f, -7.5f, 7.5f, -1.0f, 1.0f);  // l, r, b, t, near, far
Mesh sprite = MeshCreateQuad();
Texture tex;
TextureInit(&tex, "assets/textures/sprite.png");
```

### For 2.5D Games
Orthographic camera + 3D meshes:
```c
CameraSetOrthographic(&camera, -10.0f, 10.0f, -7.5f, 7.5f, -1.0f, 1.0f);
glEnable(GL_DEPTH_TEST);  // Still use depth testing
Mesh cube = MeshCreateCube();
```

## Project Structure

```
opengl-c-macos-template/
├── CMakeLists.txt          # Build configuration
├── src/                    # Source files
│   ├── main.c              # Entry point & game loop
│   ├── Shader.c            # Shader management (Init/Destroy)
│   ├── Mesh.c              # VAO/VBO/EBO wrapper (Init/Destroy)
│   ├── Texture.c           # Texture loading (Init/Destroy)
│   └── Camera.c            # Camera matrices
├── include/engine/         # Public headers
│   ├── Shader.h
│   ├── Mesh.h
│   ├── Texture.h
│   └── Camera.h
├── shaders/                # GLSL shaders
│   ├── basic.vert
│   └── basic.frag
├── .github/workflows/      # CI (macOS, Linux, Windows builds)
├── scripts/                # Build scripts
│   └── build-deps.sh       # Linux dependency checker
└── external/               # Dependencies (git submodules)
    ├── glfw/               # Windowing (submodule, 3.5.1)
    ├── cglm/               # Math library (submodule, v0.9.6, header-only)
    ├── glad/               # OpenGL 4.1 core loader (generated, vendored)
    └── stb/                # STB_image header
```

## Extending the Template

**Add a new module:**
1. Create `include/engine/YourModule.h` and `src/YourModule.c`
2. Add to `CMakeLists.txt`: `add_library(engine STATIC ... src/YourModule.c)`
3. If it owns a resource, give it the `Init`/`Destroy` pair convention

**Add shaders:**
Place in `shaders/`, load with: `ShaderInit(&s, "shaders/custom.vert", "shaders/custom.frag");`

**Add textures:**
Create an assets directory (e.g. `assets/textures/`), copy it to the build directory in `CMakeLists.txt` the same way `shaders/` is copied, then load with: `TextureInit(&t, "assets/textures/sprite.png");`

**Regenerate the GLAD loader** (e.g. to add extensions):

```bash
uvx --from glad2 glad --api 'gl:core=4.1' --extensions '' --out-path external/glad --reproducible c
```

## Common Issues

**GLFW fails to initialize:** Install OpenGL drivers (`mesa-utils` on Linux)

**Window creation fails:** Your GPU/driver must support OpenGL 4.1 core profile — check with `glxinfo | grep "core profile version"` on Linux

**Missing submodules:** Run `git submodule update --init --recursive`

**Shader not found:** Run the executable from the build directory — shaders are copied there at configure time

## Learn More

- [LearnOpenGL.com](https://learnopengl.com/) - Modern OpenGL tutorial (C++ examples, concepts carry over)
- [OpenGL Wiki](https://www.khronos.org/opengl/wiki/) - Official reference
- [GLFW Docs](https://www.glfw.org/documentation.html) - Window management
- [cglm Docs](https://cglm.readthedocs.io/) - Math library

## License

MIT License - See [LICENSE](LICENSE) file.

---

**Ready to build your game?** Click "Use this template" on GitHub to get started! 🎮
