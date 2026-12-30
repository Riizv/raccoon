# Raccoon

A small C++17 desktop application built with [Dear ImGui](https://github.com/ocornut/imgui) and SDL3.
It features a **File View** panel that lists the regular files in the current working directory.

## Features

- Dear ImGui user interface rendered through the SDL3 renderer backend
- File View panel listing files in the current directory
- Makefile-based build with automatic header dependency tracking (`-MMD -MP`)

## Requirements

- A C++17 compiler (GCC or Clang)
- GNU Make
- `pkg-config`
- SDL3 development files (detected via `pkg-config sdl3`)
- Git (only needed for `make check-lib`)

## Getting Dear ImGui

The project expects Dear ImGui in `lib/imgui`. To clone it automatically:

```sh
make check-lib
```

Or clone it manually:

```sh
git clone https://github.com/ocornut/imgui.git lib/imgui
```

## Build

```sh
make -j2
```

The resulting binary is placed at `build/make/raccoon`.
Object files and dependency files (`.d`) are stored under `build/make/` as well.

## Run

```sh
make run
```

or directly:

```sh
./build/make/raccoon
```

## Clean

```sh
make clean
```

This removes the whole `build/make` directory.

## Project Structure

```
.
├── Makefile
├── main.cpp
├── src/
│   └── file_view/
│       ├── file_view.cpp
│       └── file_view.h
└── lib/
    └── imgui/          # cloned by `make check-lib`
```

## Available Make Targets

- `all` - builds the application (default target)
- `run` - builds and runs the application
- `clean` - removes the build directory
- `check-lib` - clones Dear ImGui into `lib/imgui` if it is missing

## Configuration

The Makefile can be adjusted through the following variables:

- `CXX` - compiler to use (default: `g++`)
- `CXXSTD` - C++ standard flag (default: `-std=c++17`)
- `CXXFLAGS` - compiler flags (default: `-O2 -Wall -Wextra -pedantic`)
- `BUILD_DIR` - output directory for objects and the binary (default: `build/make`)
- `IMGUI_DIR` - location of Dear ImGui (default: `lib/imgui`)
- `IMGUI_URL` - repository URL used by `make check-lib`
