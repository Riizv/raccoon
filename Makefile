CXX ?= g++
PKG_CONFIG ?= pkg-config

BUILD_DIR := build/make
TARGET := $(BUILD_DIR)/raccoon
IMGUI_DIR := lib/imgui
SRC_DIR := src
LIB_DIR := lib
IMGUI_URL := https://github.com/ocornut/imgui.git

SOURCES := \
	main.cpp \
	$(IMGUI_DIR)/imgui.cpp \
	$(IMGUI_DIR)/imgui_demo.cpp \
	$(IMGUI_DIR)/imgui_draw.cpp \
	$(IMGUI_DIR)/imgui_tables.cpp \
	$(IMGUI_DIR)/imgui_widgets.cpp \
	$(IMGUI_DIR)/backends/imgui_impl_sdl3.cpp \
	$(IMGUI_DIR)/backends/imgui_impl_sdlrenderer3.cpp \
	$(SRC_DIR)/file_view/file_view.cpp


OBJECTS := $(addprefix $(BUILD_DIR)/,$(SOURCES:.cpp=.o))
DEPS := $(OBJECTS:.o=.d)

SDL_CFLAGS = $(shell $(PKG_CONFIG) --cflags sdl3)
SDL_LIBS = $(shell $(PKG_CONFIG) --libs sdl3)

CXXSTD ?= -std=c++17
CXXFLAGS ?= -O2 -Wall -Wextra -pedantic
PROJECT_CPPFLAGS := -I. -I$(IMGUI_DIR) -I$(IMGUI_DIR)/backends $(SDL_CFLAGS)

.PHONY: all clean run check-lib

all: $(TARGET)

$(TARGET): $(OBJECTS)
	@mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) -o $@ $^ $(SDL_LIBS) $(LDLIBS)

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(PROJECT_CPPFLAGS) $(CXXSTD) $(CXXFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	$(RM) -r $(BUILD_DIR)

-include $(DEPS)

check-lib:
    @if [ -d "$(IMGUI_DIR)" ]; then \
        echo "Library $(IMGUI_DIR) is present."; \
    else \
        echo "Library $(IMGUI_DIR) isn't present - cloning from git..."; \
        mkdir -p "$(LIB_DIR)"; \
        git clone "$(IMGUI_URL)" "$(IMGUI_DIR)"; \
    fi
