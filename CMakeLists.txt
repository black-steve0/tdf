cmake_minimum_required(VERSION 3.24)
project(tdf LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

include(FetchContent)

# raylib
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.2
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

# Dear ImGui + rlImGui backend
FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.93.1
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui)

FetchContent_Declare(rlImGui
    GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git
    GIT_TAG 5c17e70e98ae9f50ca94bdcad0e3b3536b46a203
)
FetchContent_MakeAvailable(rlImGui)

add_library(imgui STATIC
    "${imgui_SOURCE_DIR}/imgui.cpp"
    "${imgui_SOURCE_DIR}/imgui_demo.cpp"
    "${imgui_SOURCE_DIR}/imgui_draw.cpp"
    "${imgui_SOURCE_DIR}/imgui_tables.cpp"
    "${imgui_SOURCE_DIR}/imgui_widgets.cpp"
    "${rlimgui_SOURCE_DIR}/rlImGui.cpp"
)
target_include_directories(imgui PUBLIC
    "${imgui_SOURCE_DIR}"
    "${rlimgui_SOURCE_DIR}"
)
target_compile_definitions(imgui PUBLIC
    IMGUI_DISABLE_OBSOLETE_FUNCTIONS
    IMGUI_DISABLE_OBSOLETE_KEYIO
)
target_link_libraries(imgui PUBLIC raylib)

# RmlUi
set(RMLUI_SAMPLES OFF CACHE BOOL "" FORCE)
set(RMLUI_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(RmlUi
    GIT_REPOSITORY https://github.com/mikke89/RmlUi.git
    GIT_TAG 6.3
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(RmlUi)

# cereal (header-only serialization)
FetchContent_Declare(cereal
    GIT_REPOSITORY https://github.com/USCiLab/cereal.git
    GIT_TAG v1.3.2
    GIT_SHALLOW TRUE
    SOURCE_SUBDIR no-cmake
)
FetchContent_MakeAvailable(cereal)

add_library(rmlui_renderer STATIC
    "${rmlui_SOURCE_DIR}/Backends/RmlUi_Renderer_GL3.cpp"
)
target_include_directories(rmlui_renderer PUBLIC "${rmlui_SOURCE_DIR}/Backends")
target_include_directories(rmlui_renderer PRIVATE "${raylib_SOURCE_DIR}/src/external")
target_compile_definitions(rmlui_renderer PRIVATE "RMLUI_GL3_CUSTOM_LOADER=\"glad.h\"")
target_link_libraries(rmlui_renderer PUBLIC RmlUi::RmlUi)

add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/src/assets"
        "${CMAKE_CURRENT_BINARY_DIR}/assets"
)

configure_file("${rmlui_SOURCE_DIR}/Samples/assets/LatoLatin-Regular.ttf" "${CMAKE_CURRENT_BINARY_DIR}/LatoLatin-Regular.ttf" COPYONLY)

# These .cpp files are included into main.cpp's unity build and must not be
# compiled as separate translation units (that would duplicate symbols at link time).
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
list(FILTER SOURCES EXCLUDE REGEX "/render/(render|menus/start)[.]cpp$")

add_executable(tdf ${SOURCES})
add_dependencies(tdf copy_assets)
target_include_directories(tdf PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src" "${cereal_SOURCE_DIR}/include")
target_link_libraries(tdf PRIVATE raylib imgui rmlui_renderer)

# Entity save fields are discovered through C++26 reflection.
target_compile_features(tdf PRIVATE cxx_std_26)
target_compile_options(tdf PRIVATE -freflection)
