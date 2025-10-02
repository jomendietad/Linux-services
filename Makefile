# Makefile for the Sensor Logger Assignment

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
LDFLAGS =

# Source and build directories
SRC_DIR = src
BUILD_DIR = build
SRC = $(SRC_DIR)/sensor_logger.c

# Target executable
TARGET = $(BUILD_DIR)/sensor_logger

# Default target: build the executable
all: $(TARGET)

# Rule to build the target executable
$(TARGET): $(SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

# Rule to create the build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Clean up build artifacts
clean:
	rm -rf $(BUILD_DIR)

# Phony targets
.PHONY: all clean
