# TinyGL

A minimal renderer made with C++20 and OpenGL 3.3.

## Dependencies

Install CMake, a C++20 compiler, and vcpkg. The included manifest declares
GLFW and GLAD (OpenGL 3.3). Configure CMake with the vcpkg toolchain file:

```powershell
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=x64-mingw-static
cmake --build build
```

Run `build\Debug\TinyGL.exe` for a Debug build or `build\Release\TinyGL.exe`
for a Release build on Visual Studio. Single-configuration generators place
the executable directly in `build`.
