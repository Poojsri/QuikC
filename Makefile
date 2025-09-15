# QuikC - Cross-platform C CLI Tool Makefile

# Project configuration
PROJECT_NAME = quikc
VERSION = 1.0.0

# Directories
SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build
EXAMPLES_DIR = examples

# Source files
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I$(INCLUDE_DIR)
LDFLAGS = 

# Platform detection
ifeq ($(OS),Windows_NT)
    PLATFORM = windows
    EXECUTABLE = $(BUILD_DIR)/$(PROJECT_NAME).exe
    RM = del /Q
    MKDIR = mkdir
    PATH_SEP = \\
else
    UNAME_S := $(shell uname -s)
    ifeq ($(UNAME_S),Linux)
        PLATFORM = linux
    endif
    EXECUTABLE = $(BUILD_DIR)/$(PROJECT_NAME)
    RM = rm -f
    MKDIR = mkdir -p
    PATH_SEP = /
endif

# Build targets
.PHONY: all clean install test examples

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS) | $(BUILD_DIR)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	$(MKDIR) $(BUILD_DIR)

clean:
ifeq ($(OS),Windows_NT)
	if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)
else
	$(RM) -r $(BUILD_DIR)
endif

install: $(EXECUTABLE)
	@echo "Installation target - copy $(EXECUTABLE) to your PATH"

test: $(EXECUTABLE)
	@echo "Running tests..."
	$(EXECUTABLE) --version
	$(EXECUTABLE) --help

examples: $(EXECUTABLE)
	@echo "Testing with example files..."
	$(EXECUTABLE) $(EXAMPLES_DIR)/hello.c

# Development helpers
debug: CFLAGS += -g -DDEBUG
debug: $(EXECUTABLE)

release: CFLAGS += -O2 -DNDEBUG
release: clean $(EXECUTABLE)