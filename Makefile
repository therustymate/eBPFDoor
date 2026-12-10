CXX := g++
STRIP := strip

NAME := ebpfdoor
VERSION := 3.0.0
ARCH := x64

SRC_DIR := src
INC_DIR := include
BUILD_DIR := build
BIN_DIR := bin

TARGET := $(BIN_DIR)/$(NAME)_$(VERSION)_$(ARCH)

# -------------------------------------------
# Source Files
# -------------------------------------------

SRCS := $(shell find $(SRC_DIR) -type f -name '*.cpp')
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

# -------------------------------------------
# Includes
# -------------------------------------------

INC_DIRS := $(shell find $(INC_DIR) -type d)
INCLUDES := $(addprefix -I,$(INC_DIRS))

# -------------------------------------------
# Compiler Flags
# -------------------------------------------

CPPFLAGS := \
	$(INCLUDES)

CXXFLAGS := \
	-std=gnu++17 \
	-m64 \
	-Wall \
	-Wextra \
	-O2 \
	-MMD \
	-MP

LDFLAGS := \
	-m64 \
	-Wl,-Map=$(BUILD_DIR)/$(NAME).map

LDLIBS :=

# -------------------------------------------
# Build
# -------------------------------------------

.DEFAULT_GOAL := all

.PHONY: all clean rebuild

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@
	@echo "Build Success: $(TARGET)"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

# -------------------------------------------
# Utilities
# -------------------------------------------

strip: $(TARGET)
	$(STRIP) $<
	@echo "Stripped: $<"

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(TARGET)

rebuild:
	$(MAKE) clean
	$(MAKE) all

-include $(DEPS)