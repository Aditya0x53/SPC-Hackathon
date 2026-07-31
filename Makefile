CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Werror -pedantic -O2
INCLUDES := -Iinclude

# Directories
SRC_DIR  := src
OBJ_DIR  := obj
BIN_DIR  := .

# Target executable name (Fixed: removed leading slash)
TARGET   := chronicle

# Find all source files and generate object file paths
SRCS     := $(wildcard $(SRC_DIR)/*.cpp)
OBJS     := $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# Default rule (runs when you type 'make')
all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)
	@echo "Build successful! Executable created at: $(TARGET)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(TARGET)
	@echo "Cleaned up object files and executables."

run: all
	./$(TARGET)

.PHONY: all clean run
