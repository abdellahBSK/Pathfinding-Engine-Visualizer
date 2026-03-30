# ============================================================
# Project Configuration
# ============================================================
PROJECT_NAME := pathfinding_server
TARGET_NAME  := $(PROJECT_NAME)

# Toolchain
CXX      ?= g++
AR       ?= ar
RM       ?= rm -rf

# ============================================================
# Build Modes
# ============================================================
BUILD_MODE ?= release

CXXFLAGS_COMMON := -std=c++17 -Wall -Wextra -Iinclude -pthread -fPIE
CXXFLAGS_DEBUG  := -O0 -g -DDEBUG
CXXFLAGS_RELEASE:= -O2 -DNDEBUG

ifeq ($(BUILD_MODE),debug)
	CXXFLAGS := $(CXXFLAGS_COMMON) $(CXXFLAGS_DEBUG)
else
	CXXFLAGS := $(CXXFLAGS_COMMON) $(CXXFLAGS_RELEASE)
endif

# ============================================================
# Directory Layout
# ============================================================
SRC_DIR   := src
BUILD_DIR := build
BIN_DIR   := bin

# ============================================================
# OS Detection
# ============================================================
ifeq ($(OS),Windows_NT)
	TARGET_EXT := .exe
	LDFLAGS    := -lws2_32 -pthread
	MKDIR_CMD  := powershell -Command "if (-not (Test-Path '$1')) { New-Item -ItemType Directory -Path '$1' | Out-Null }"
	RM_CMD     := rmdir /s /q
else
	TARGET_EXT :=
	LDFLAGS    := -pthread -pie
	MKDIR_CMD  = mkdir -p "$(1)"
	RM_CMD     := rm -rf
endif

# ============================================================
# Sources
# ============================================================
SOURCES := \
	$(SRC_DIR)/main.cpp \
	$(SRC_DIR)/domain/Grid.cpp \
	$(SRC_DIR)/infrastructure/algorithms/PathfindingAlgorithm.cpp \
	$(SRC_DIR)/infrastructure/algorithms/BFS.cpp \
	$(SRC_DIR)/infrastructure/algorithms/Dijkstra.cpp \
	$(SRC_DIR)/infrastructure/algorithms/AStar.cpp \
	$(SRC_DIR)/application/PathfindingService.cpp \
	$(SRC_DIR)/api/RequestParser.cpp \
	$(SRC_DIR)/api/ResponseBuilder.cpp \
	$(SRC_DIR)/infrastructure/server/HttpServer.cpp

OBJECTS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))

# ============================================================
# Target
# ============================================================
TARGET := $(BIN_DIR)/$(TARGET_NAME)$(TARGET_EXT)

# ============================================================
# Default Rule
# ============================================================
all: $(TARGET)

# ============================================================
# Link
# ============================================================
$(TARGET): $(OBJECTS)
	@echo [LINK] $@
	@$(call MKDIR_CMD,$(BIN_DIR))
	$(CXX) $^ -o $@ $(LDFLAGS)

# ============================================================
# Compile
# ============================================================
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@echo [CXX] $<
	@$(call MKDIR_CMD,$(dir $@))
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ============================================================
# Utility Targets
# ============================================================
clean:
	@echo [CLEAN]
	@$(RM_CMD) $(BUILD_DIR) $(BIN_DIR) 2>nul || true

run: all
	@echo [RUN]
	./$(TARGET)

debug:
	@$(MAKE) BUILD_MODE=debug

release:
	@$(MAKE) BUILD_MODE=release

# ============================================================
# Phony
# ============================================================
.PHONY: all clean run debug release
