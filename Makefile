
CC := gcc
STRIP := strip

NAME := ebpfdoor
VERSION := 2.0.0
ARCH := x64

SRC_DIR := src
INC_DIR := include
BUILD_DIR := build
BIN_DIR := bin

BPFTOOL_VERSION := v7.8.1
BPFTOOL_ARCH    := amd64
BPFTOOL         := ./bin/bpftool
BPFTOOL_URL     := https://github.com/libbpf/bpftool/releases/download/$(BPFTOOL_VERSION)/bpftool-$(BPFTOOL_VERSION)-$(BPFTOOL_ARCH).tar.gz

TARGET := $(BIN_DIR)/$(NAME)_$(VERSION)_$(ARCH)

# -------------------------------------------
# Source Files
# -------------------------------------------

SRCS := $(shell find $(SRC_DIR) -type f -name '*.c')
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))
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

CFLAGS := \
	-std=gnu17 \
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

.PHONY: all tools clean rebuild

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@
	@echo "Build Success: $(TARGET)"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# -------------------------------------------
# Utilities
# -------------------------------------------

$(BPFTOOL):
	mkdir -p $(dir $@)
	curl -fsSL "$(BPFTOOL_URL)" | tar -xz -C $(dir $@)
	chmod +x $@

tools: $(BPFTOOL)

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(TARGET)

rebuild:
	$(MAKE) clean
	$(MAKE) all

-include $(DEPS)
