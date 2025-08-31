cmake_minimum_required(VERSION 3.14)
project(MyRenderer)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

# ---- GLFW ----
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG latest
)
FetchContent_MakeAvailable(glfw)

# ---- GLM ----
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG master
)
FetchContent_MakeAvailable(glm)

# ---- assimp ----
FetchContent_Declare(
    assimp
    GIT_REPOSITORY https://github.com/assimp/assimp.git
    GIT_TAG master
)
FetchContent_MakeAvailable(assimp)

# ---- stb_image ----
FetchContent_Declare(
    stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG master
)
FetchContent_MakeAvailable(stb)

# ---- glbinding ----
FetchContent_Declare(
    glbinding
    GIT_REPOSITORY https://github.com/cginternals/glbinding.git
    GIT_TAG master
)
FetchContent_MakeAvailable(glbinding)

# ---- ImGui ----
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.0    # or "docking" if you want docking branch
)
FetchContent_MakeAvailable(imgui)

# ---- OpenGL ----
find_package(OpenGL REQUIRED)

# === ImGui core library ===
add_library(imgui
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
)

target_include_directories(imgui PUBLIC
    ${imgui_SOURCE_DIR}
)

# === ImGui backends (GLFW + OpenGL3) ===
add_library(imgui_backend
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(imgui_backend PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)

target_link_libraries(imgui_backend PUBLIC
    imgui
    glfw
    OpenGL::GL
)

# === Your executable ===
add_executable(MyRenderer
    src/main.cpp
    src/object3d.cpp
    src/shader.cpp
    src/camera.cpp
    src/light.cpp
    src/scene.cpp
    src/transform.cpp
    src/entity.cpp
)

target_include_directories(MyRenderer PRIVATE
    ${CMAKE_SOURCE_DIR}/include   # your headers
    ${stb_SOURCE_DIR}             # stb headers
)

target_link_libraries(MyRenderer PRIVATE
    glfw
    glm
    assimp
    glbinding::glbinding
    OpenGL::GL
    imgui_backend   
)
