GBDK_HOME ?= $(HOME)/gbdk
LCC        = $(GBDK_HOME)/bin/lcc

BUILD_DIR  = build
SRC_DIR    = src
ROM        = $(BUILD_DIR)/stick-together.gbc

# CGB-only ROM (-Wm-yC sets 0x143 = 0xC0), valid 11-char CGB header title
LCCFLAGS   = -Wa-l -Wl-m -Wl-j -Wm-yC -Wm-yn"STICKTOGETH"

SRCS       = $(SRC_DIR)/main.c \
             $(SRC_DIR)/tiles.c \
             $(SRC_DIR)/map_burrowen.c \
             $(SRC_DIR)/dialogue.c \
             $(SRC_DIR)/sound.c

OBJS       = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

.PHONY: all clean run

all: $(ROM)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(LCC) -c -o $@ $<

$(ROM): $(OBJS) | $(BUILD_DIR)
	$(LCC) $(LCCFLAGS) -o $@ $(OBJS)

run: $(ROM)
	open -a /Applications/SameBoy.app $(ROM)

clean:
	rm -rf $(BUILD_DIR)
