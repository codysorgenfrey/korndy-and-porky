GBDK_HOME ?= $(HOME)/gbdk
LCC        = $(GBDK_HOME)/bin/lcc
PNG2ASSET  = $(GBDK_HOME)/bin/png2asset

BUILD_DIR  = build
GEN_DIR    = $(BUILD_DIR)/gen
SRC_DIR    = src
ROM        = $(BUILD_DIR)/stick-together.gbc

# CGB-only ROM (-Wm-yC sets 0x143 = 0xC0), valid 11-char CGB header title
LCCFLAGS   = -Wa-l -Wl-m -Wl-j -Wm-yC -Wm-yn"STICKTOGETH"
CFLAGS     = -I$(SRC_DIR) -I$(GEN_DIR)
P2A_FLAGS  = -map -tiles_only -keep_duplicate_tiles -noflip -keep_palette_order -no_palettes -max_palettes 1

GEN_SRCS   = $(GEN_DIR)/bg_tileset.c \
             $(GEN_DIR)/korndy.c \
             $(GEN_DIR)/porky.c \
             $(GEN_DIR)/npcs.c \
             $(GEN_DIR)/portraits.c

GEN_HDRS   = $(GEN_SRCS:.c=.h)

SRCS       = $(SRC_DIR)/main.c \
             $(SRC_DIR)/tiles.c \
             $(SRC_DIR)/map_burrowen.c \
             $(SRC_DIR)/dialogue.c \
             $(SRC_DIR)/sound.c

OBJS       = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS)) \
             $(patsubst $(GEN_DIR)/%.c,$(BUILD_DIR)/gen_%.o,$(GEN_SRCS))

.PHONY: all assets clean run

all: $(ROM)

assets:
	python3 tools/generate_assets.py

$(BUILD_DIR) $(GEN_DIR):
	mkdir -p $@

$(GEN_DIR)/bg_tileset.c $(GEN_DIR)/bg_tileset.h: assets/tiles/bg_tileset.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -o $(GEN_DIR)/bg_tileset.c

$(GEN_DIR)/korndy.c $(GEN_DIR)/korndy.h: assets/sprites/korndy.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -o $(GEN_DIR)/korndy.c

$(GEN_DIR)/porky.c $(GEN_DIR)/porky.h: assets/sprites/porky.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -o $(GEN_DIR)/porky.c

$(GEN_DIR)/npcs.c $(GEN_DIR)/npcs.h: assets/sprites/npcs.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -o $(GEN_DIR)/npcs.c

$(GEN_DIR)/portraits.c $(GEN_DIR)/portraits.h: assets/portraits/portraits.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -o $(GEN_DIR)/portraits.c

$(BUILD_DIR)/gen_%.o: $(GEN_DIR)/%.c | $(BUILD_DIR)
	$(LCC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(GEN_HDRS) | $(BUILD_DIR)
	$(LCC) $(CFLAGS) -c -o $@ $<

$(ROM): $(OBJS) | $(BUILD_DIR)
	$(LCC) $(LCCFLAGS) -o $@ $(OBJS)

run: $(ROM)
	open -a /Applications/SameBoy.app $(ROM)

clean:
	rm -rf $(BUILD_DIR)
