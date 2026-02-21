CXX := g++
CXXFLAGS := -Wall -Wextra -pedantic -std=c++20 -g -gdwarf-4
BUILD_DIR := build
TARGET := game

SRC := $(wildcard *.cpp)
OBJ := $(SRC:%.cpp=$(BUILD_DIR)/%.o)
DEP := $(OBJ:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@

$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

-include $(DEP)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

run: $(TARGET)
	./$(TARGET) ./configs/01_game_config.txt ./configs/message_config.txt

.PHONY: all clean run