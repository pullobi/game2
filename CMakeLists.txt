cmake_minimum_required(VERSION 3.16)
project(game2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -----------------------------
# Output directory: dist/
# -----------------------------
set(DIST_DIR "${CMAKE_SOURCE_DIR}/dist")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${DIST_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${DIST_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${DIST_DIR}")

# -----------------------------
# Dependencies
# -----------------------------
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)
find_package(glm REQUIRED)

# -----------------------------
# ImGui (local source build)
# -----------------------------
set(IMGUI_DIR "${CMAKE_SOURCE_DIR}/src/Renderer/imgui")

set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/imgui_impl_opengl3.cpp
)

# -----------------------------
# Project sources
# -----------------------------
file(GLOB_RECURSE APP_SOURCES
    src/*.cpp
)

add_executable(game2
    ${APP_SOURCES}
    ${IMGUI_SOURCES}
)

# -----------------------------
# Include paths
# -----------------------------
target_include_directories(game2 PRIVATE
    src
    ${IMGUI_DIR}
)

# -----------------------------
# Link libraries
# -----------------------------
target_link_libraries(game2 PRIVATE
    OpenGL::GL
    glfw
    GLEW::GLEW
    glm::glm
)

# -----------------------------
# Copy resources to dist/
# -----------------------------
add_custom_target(copy_resources ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/resources"
            "${DIST_DIR}/resources"
    COMMENT "Copying resources to dist/resources"
)

add_dependencies(game2 copy_resources)