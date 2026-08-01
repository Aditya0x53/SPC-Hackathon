# Compiler and flags
CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -Iinclude

# Targets and paths
TARGET   := chronicle
SRC_DIR  := src
OBJ_DIR  := obj

# Source files and corresponding object files
SRCS     := $(wildcard $(SRC_DIR)/*.cpp)
OBJS     := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

# Default target
all: $(TARGET)

# Link object files to create the main binary
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@
	@echo "Build successful! Executable created at: ./$@"

# Compile source files into object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Create object directory if it doesn't exist
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Clean up build artifacts
clean:
	rm -rf $(OBJ_DIR) $(TARGET)
	@echo "Cleaned build directory."

.PHONY: all clean