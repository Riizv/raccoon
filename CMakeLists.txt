cmake_minimum_required(VERSION 3.16)

project(raccoon LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# generates compile_commands.json for clangd and other editor tools
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/lib/imgui")

# Prefer SDL's CMake package, with pkg-config as a fallback.
find_package(SDL3 3.1.8 QUIET CONFIG)
if(TARGET SDL3::SDL3)
    set(SDL3_TARGET SDL3::SDL3)
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SDL3_PC REQUIRED IMPORTED_TARGET sdl3>=3.1.8)
    set(SDL3_TARGET PkgConfig::SDL3_PC)
endif()

add_executable(raccoon
    main.cpp
    "${IMGUI_DIR}/imgui.cpp"
    "${IMGUI_DIR}/imgui_demo.cpp"
    "${IMGUI_DIR}/imgui_draw.cpp"
    "${IMGUI_DIR}/imgui_tables.cpp"
    "${IMGUI_DIR}/imgui_widgets.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_sdlrenderer3.cpp"
)

target_include_directories(raccoon PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${IMGUI_DIR}"
    "${IMGUI_DIR}/backends"
)

target_link_libraries(raccoon PRIVATE ${SDL3_TARGET})
