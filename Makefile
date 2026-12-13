# ============================
# Compiler
# ============================

CXX := g++

TARGET := main.exe

# ============================
# Directories
# ============================

SRC_DIR := code
IMGUI_DIR := guilib/imgui
BUILD_DIR := build

# ============================
# Include directories
# ============================

INCLUDES := \
-I/ucrt64/include/SDL2 \
-Icode \
-I$(IMGUI_DIR) \
-I$(IMGUI_DIR)/backends

# ============================
# Libraries
# ============================

LIBS := \
-lmingw32 \
-lSDL2main \
-lSDL2 \
-lSDL2_image \
-lSDL2_ttf

# ============================
# Compiler Flags
# ============================

CXXFLAGS := -std=c++20 -Wall -MMD -MP $(INCLUDES)

# ============================
# Source files
# ============================

SRC := $(shell find code guilib/imgui -name "*.cpp")

# Remove imgui_demo.cpp if you don't use it
SRC := $(filter-out guilib/imgui/imgui_demo.cpp,$(SRC))

# ============================
# Object files
# ============================

OBJ := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRC))

DEP := $(OBJ:.o=.d)

# ============================
# Build
# ============================

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@ $(LIBS)

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(TARGET)

-include $(DEP)

# RECOMENDED: type make -j run