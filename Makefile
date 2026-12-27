# Variables
CC = gcc
CFLAGS = -Wall -Wextra -Werror -O2 -g
SRC_DIR = src
BUILD_DIR = build
PROG_NAME = AsciiVisualizer3D

SRC_FILES = $(SRC_DIR)/main.c\
			$(SRC_DIR)/screen/screen.c\
			$(SRC_DIR)/screen/light.c\
			$(SRC_DIR)/screen/terminal.c\
			$(SRC_DIR)/shapes/shape.c\
			$(SRC_DIR)/shapes/cube.c\
			$(SRC_DIR)/shapes/torus.c

OBJ_FILES = $(SRC_FILES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEP_FILES = $(OBJ_FILES:.o=.d)

all: $(BUILD_DIR)/$(PROG_NAME)

$(BUILD_DIR)/$(PROG_NAME): $(OBJ_FILES)
	$(CC) $(CFLAGS) -o $@ $^ -lm

# -MMD -MP : recompile aussi quand un fichier .h change
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c -o $@ $<

run: all
	./$(BUILD_DIR)/$(PROG_NAME)

clean:
	rm -rf $(BUILD_DIR)

-include $(DEP_FILES)

.PHONY: all run clean
