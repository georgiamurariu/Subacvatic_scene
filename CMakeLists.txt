cmake_minimum_required(VERSION 3.20)
project(OpenGL_HelloWindow)

set(CMAKE_CXX_STANDARD 20)

add_compile_definitions(GL_SILENCE_DEPRECATION)

include_directories(/usr/local/include)
link_directories(/usr/local/lib)

add_executable(OpenGL_HelloWindow
        main.cpp
        Camera.cpp
        Shader.cpp
        Model3D.cpp
        Mesh.cpp
        tiny_obj_loader.cpp
)

target_link_libraries(OpenGL_HelloWindow
        glfw
        "-framework OpenGL"
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
)

file(COPY ${CMAKE_SOURCE_DIR}/textures DESTINATION ${CMAKE_BINARY_DIR})
file(COPY ${CMAKE_SOURCE_DIR}/objects  DESTINATION ${CMAKE_BINARY_DIR})
file(COPY ${CMAKE_SOURCE_DIR}/shaders  DESTINATION ${CMAKE_BINARY_DIR})
