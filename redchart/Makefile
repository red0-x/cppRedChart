# RedChart build. Needs: g++ (C++17), pkg-config, SDL3, libcurl, OpenGL.
#   make         build the GUI    -> build/redchart
#   make cli     build the CLI    -> build/redchart-cli
#   make test    build and run the CSV loader tests
#   make clean

CXX      ?= g++
BUILD    := build
OBJDIR   := $(BUILD)/obj

PKGS     := sdl3 libcurl
CXXFLAGS ?= -O2
CXXFLAGS += -std=c++17 -Wall -MMD -MP -DSDL_DISABLE_IMMINTRIN_H \
            -I./modules/imgui -I./modules/imgui/backends -I./modules \
            $(shell pkg-config --cflags $(PKGS))
LDLIBS   := $(shell pkg-config --libs $(PKGS)) -lGL -ldl -lpthread

IMGUI_SRC := \
    modules/imgui/imgui.cpp \
    modules/imgui/imgui_draw.cpp \
    modules/imgui/imgui_widgets.cpp \
    modules/imgui/imgui_tables.cpp \
    modules/imgui/imgui_demo.cpp \
    modules/imgui/implot.cpp \
    modules/imgui/implot_items.cpp \
    modules/imgui/implot_demo.cpp \
    modules/imgui/backends/imgui_impl_sdl3.cpp \
    modules/imgui/backends/imgui_impl_opengl3.cpp

GUI_SRC  := gui.cpp handler.cpp fetcher.cpp $(IMGUI_SRC)
CLI_SRC  := main.cpp handler.cpp
TEST_SRC := tests/test_handler.cpp handler.cpp

obj = $(patsubst %.cpp,$(OBJDIR)/%.o,$(1))

.PHONY: all gui cli test clean
all: gui
gui: $(BUILD)/redchart
cli: $(BUILD)/redchart-cli

$(BUILD)/redchart: $(call obj,$(GUI_SRC))
	$(CXX) $^ $(LDLIBS) -o $@

$(BUILD)/redchart-cli: $(call obj,$(CLI_SRC))
	$(CXX) $^ -o $@

$(BUILD)/test_handler: $(call obj,$(TEST_SRC))
	$(CXX) $^ -o $@

test: $(BUILD)/test_handler
	./$(BUILD)/test_handler

$(OBJDIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR) $(BUILD)/redchart $(BUILD)/redchart-cli $(BUILD)/test_handler

-include $(shell find $(OBJDIR) -name '*.d' 2>/dev/null)
