# OpenGL Hello Window Project

## Description
This project demonstrates the use of OpenGL to create a simple window and render 3D objects. It includes features such as loading 3D models, applying textures, and using shaders for rendering. The project is structured to allow easy extension and experimentation with OpenGL features.

## Project Structure
- **Camera.cpp / Camera.hpp**: Implements a camera system for navigating the 3D scene.
- **Mesh.cpp / Mesh.hpp**: Handles the representation and rendering of 3D meshes.
- **Model3D.cpp / Model3D.hpp**: Manages loading and rendering of 3D models.
- **Shader.cpp / Shader.hpp**: Provides utilities for compiling and using OpenGL shaders.
- **stb_image.cpp / stb_image.h**: Library for loading textures.
- **tiny_obj_loader.cpp / tiny_obj_loader.h**: Library for loading .obj files.
- **shaders/**: Contains vertex and fragment shaders used in the project.
- **textures/**: Directory for texture files.
- **objects/**: Directory for 3D model files (.mtl).

## Build Instructions
1. Ensure you have CMake installed on your system.
2. Open the project in CLion or any CMake-compatible IDE.
3. Configure the project using CMake.
4. Build the project using the IDE or the command line.

## Run Instructions
1. After building, navigate to the build directory (e.g., `cmake-build-debug/` or `cmake-build-release/`).
2. Run the `OpenGL_HelloWindow` executable.
3. Use the following keys to navigate and interact with the scene:
   - `W`, `A`, `S`, `D`: Move the camera forward, left, backward, and right.
   - Mouse movement: Look around the scene.
   - `Esc`: Exit the application.

## Controls
- Press `T` to switch to top view.
- Press `P` to enable wireframe mode for objects.
- Press `O` to fill objects.
- Press `F` to enable smooth surface or textures.

## Dependencies
- OpenGL
- GLAD
- GLFW
- stb_image
- tiny_obj_loader

## Features
- 3D model loading and rendering.
- Texture mapping.
- Shader-based rendering.
- Camera navigation.

## Future Improvements
- Add support for lighting and shadows.
- Implement post-processing effects.
- Optimize performance for larger models.

## License
This project is licensed under the MIT License. Feel free to use and modify it as you like.

## Acknowledgments
- OpenGL tutorials and documentation.
- Libraries: GLAD, GLFW, stb_image, tiny_obj_loader.