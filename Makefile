GBDK_HOME ?= $(HOME)/gbdk
LCC        = $(GBDK_HOME)/bin/lcc
PNG2ASSET  = $(GBDK_HOME)/bin/png2asset

BUILD_DIR  = build
GEN_DIR    = $(BUILD_DIR)/gen
SRC_DIR    = src
ROM        = $(BUILD_DIR)/stick-together.gbc

DEV_BUILD  ?= 1

# MBC5 Banked 256KB CGB-only ROM (-Wm-yt0x19 = MBC5, -Wm-yo16 = 16 ROM banks / 256KB, -Wm-yC = CGB-only)
LCCFLAGS   = -Wa-l -Wl-m -Wl-j -Wm-yt0x19 -Wm-yo16 -Wm-yC -Wm-yn"STICKTOGETH"
CFLAGS     = -I$(SRC_DIR) -I$(GEN_DIR) -DDEV_BUILD=$(DEV_BUILD)
P2A_FLAGS  = -map -tiles_only -keep_duplicate_tiles -noflip -keep_palette_order -no_palettes -max_palettes 1

GEN_SRCS   = $(GEN_DIR)/bg_tileset.c \
             $(GEN_DIR)/korndy.c \
             $(GEN_DIR)/porky.c \
             $(GEN_DIR)/npcs.c \
             $(GEN_DIR)/portraits.c \
             $(GEN_DIR)/fluffy_spr.c \
             $(GEN_DIR)/market_npcs.c \
             $(GEN_DIR)/disguises.c \
             $(GEN_DIR)/camp_npcs.c \
             $(GEN_DIR)/pop_fx.c \
             $(GEN_DIR)/depot_spr.c

CONV_SRCS  = $(GEN_DIR)/conv_stage.c \
             $(GEN_DIR)/conv_korndy_back.c \
             $(GEN_DIR)/conv_korndy_taxi.c \
             $(GEN_DIR)/conv_korndy_duck.c \
             $(GEN_DIR)/conv_korndy_pencil.c \
             $(GEN_DIR)/conv_korndy_banana.c \
             $(GEN_DIR)/conv_porky_back.c \
             $(GEN_DIR)/conv_porky_front.c \
             $(GEN_DIR)/conv_pillowhead.c \
             $(GEN_DIR)/conv_tv.c \
             $(GEN_DIR)/conv_hedgehog.c \
             $(GEN_DIR)/conv_fluffy.c \
             $(GEN_DIR)/conv_pasterick.c \
             $(GEN_DIR)/conv_alexander.c \
             $(GEN_DIR)/conv_brad.c

GEN_HDRS   = $(GEN_SRCS:.c=.h) $(CONV_SRCS:.c=.h)
SRC_HDRS   = $(wildcard $(SRC_DIR)/*.h)

SRCS_B0    = $(SRC_DIR)/main.c \
             $(SRC_DIR)/tiles.c \
             $(SRC_DIR)/map_burrowen.c \
             $(SRC_DIR)/dialogue.c \
             $(SRC_DIR)/conv_view.c \
             $(SRC_DIR)/sound.c

OBJS       = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS_B0)) \
             $(BUILD_DIR)/map_data.o \
             $(BUILD_DIR)/scripts.o \
             $(BUILD_DIR)/conv_meta.o \
             $(BUILD_DIR)/boss_fluffy.o \
             $(BUILD_DIR)/scene_render.o \
             $(BUILD_DIR)/popping.o \
             $(BUILD_DIR)/depot.o \
             $(patsubst $(GEN_DIR)/%.c,$(BUILD_DIR)/gen_%.o,$(GEN_SRCS)) \
             $(patsubst $(GEN_DIR)/%.c,$(BUILD_DIR)/gen_%.o,$(CONV_SRCS))

.PHONY: all assets clean run

all: $(ROM)

assets:
	python3 tools/generate_assets.py
	python3 tools/generate_conv_assets.py

$(BUILD_DIR) $(GEN_DIR):
	mkdir -p $@

$(GEN_DIR)/bg_tileset.c $(GEN_DIR)/bg_tileset.h: assets/tiles/bg_tileset.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -b 1 -o $(GEN_DIR)/bg_tileset.c

$(GEN_DIR)/korndy.c $(GEN_DIR)/korndy.h: assets/sprites/korndy.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -b 1 -o $(GEN_DIR)/korndy.c

$(GEN_DIR)/porky.c $(GEN_DIR)/porky.h: assets/sprites/porky.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -b 1 -o $(GEN_DIR)/porky.c

$(GEN_DIR)/npcs.c $(GEN_DIR)/npcs.h: assets/sprites/npcs.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -b 1 -o $(GEN_DIR)/npcs.c

$(GEN_DIR)/portraits.c $(GEN_DIR)/portraits.h: assets/portraits/portraits.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -b 1 -o $(GEN_DIR)/portraits.c

$(GEN_DIR)/fluffy_spr.c $(GEN_DIR)/fluffy_spr.h: assets/sprites/fluffy_spr.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -b 1 -o $(GEN_DIR)/fluffy_spr.c

$(GEN_DIR)/market_npcs.c $(GEN_DIR)/market_npcs.h: assets/sprites/market_npcs.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -b 1 -o $(GEN_DIR)/market_npcs.c

$(GEN_DIR)/disguises.c $(GEN_DIR)/disguises.h: assets/sprites/disguises.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -b 1 -o $(GEN_DIR)/disguises.c

$(GEN_DIR)/camp_npcs.c $(GEN_DIR)/camp_npcs.h: assets/sprites/camp_npcs.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -b 1 -o $(GEN_DIR)/camp_npcs.c

$(GEN_DIR)/pop_fx.c $(GEN_DIR)/pop_fx.h: assets/sprites/pop_fx.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -b 1 -o $(GEN_DIR)/pop_fx.c

$(GEN_DIR)/depot_spr.c $(GEN_DIR)/depot_spr.h: assets/sprites/depot_spr.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -b 1 -o $(GEN_DIR)/depot_spr.c

$(GEN_DIR)/conv_%.c $(GEN_DIR)/conv_%.h: assets/conv/conv_%.png | $(GEN_DIR)
	$(PNG2ASSET) $< $(P2A_FLAGS) -b 2 -o $(GEN_DIR)/conv_$*.c

$(BUILD_DIR)/gen_conv_%.o: $(GEN_DIR)/conv_%.c | $(BUILD_DIR)
	$(LCC) $(CFLAGS) -Wf-bo2 -c -o $@ $<

$(BUILD_DIR)/gen_%.o: $(GEN_DIR)/%.c | $(BUILD_DIR)
	$(LCC) $(CFLAGS) -Wf-bo1 -c -o $@ $<

$(BUILD_DIR)/map_data.o: $(SRC_DIR)/map_data.c $(SRC_HDRS) $(GEN_HDRS) | $(BUILD_DIR)
	$(LCC) $(CFLAGS) -Wf-bo3 -c -o $@ $<

$(BUILD_DIR)/scripts.o: $(SRC_DIR)/scripts.c $(SRC_HDRS) $(GEN_HDRS) tools/check_dialogue.py | $(BUILD_DIR)
	python3 tools/check_dialogue.py $(SRC_DIR)/scripts.c
	$(LCC) $(CFLAGS) -Wf-bo4 -c -o $@ $<

$(BUILD_DIR)/sound.o: $(SRC_DIR)/sound.c $(SRC_HDRS) | $(BUILD_DIR)
	$(LCC) $(CFLAGS) -Wf-bo5 -c -o $@ $<

$(BUILD_DIR)/conv_meta.o: $(SRC_DIR)/conv_meta.c $(SRC_HDRS) | $(BUILD_DIR)
	$(LCC) $(CFLAGS) -Wf-bo5 -c -o $@ $<

$(BUILD_DIR)/boss_fluffy.o: $(SRC_DIR)/boss_fluffy.c $(SRC_HDRS) $(GEN_HDRS) | $(BUILD_DIR)
	$(LCC) $(CFLAGS) -Wf-bo6 -c -o $@ $<

$(BUILD_DIR)/scene_render.o: $(SRC_DIR)/scene_render.c $(SRC_HDRS) $(GEN_HDRS) | $(BUILD_DIR)
	$(LCC) $(CFLAGS) -Wf-bo7 -c -o $@ $<

$(BUILD_DIR)/popping.o: $(SRC_DIR)/popping.c $(SRC_HDRS) $(GEN_HDRS) | $(BUILD_DIR)
	$(LCC) $(CFLAGS) -Wf-bo8 -c -o $@ $<

$(BUILD_DIR)/depot.o: $(SRC_DIR)/depot.c $(SRC_HDRS) $(GEN_HDRS) | $(BUILD_DIR)
	$(LCC) $(CFLAGS) -Wf-bo9 -c -o $@ $<

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(SRC_HDRS) $(GEN_HDRS) | $(BUILD_DIR)
	$(LCC) $(CFLAGS) -c -o $@ $<

$(ROM): $(OBJS) | $(BUILD_DIR)
	$(LCC) $(LCCFLAGS) -o $@ $(OBJS)

run: $(ROM)
	open -a /Applications/SameBoy.app $(ROM)

clean:
	rm -rf $(BUILD_DIR)
