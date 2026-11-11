CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -Iinclude
MAIN    = main.c
SRC     = 	src/board.c \
			src/life.c \
			src/shell.c \
			src/file_io.c \
			src/stats.c \

HDR     = include/board.h include/life.h include/shell.h include/file_io.h include/stats.h
BUILD   = build
OBJ     = $(BUILD)/main.o $(SRC:src/%.c=$(BUILD)/%.o)
OUT     = game_of_life

all: $(OUT)

$(OUT): $(OBJ)
	$(CC) $(CFLAGS) -o $(OUT) $(OBJ)

$(BUILD)/main.o: $(MAIN) $(HDR)
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: src/%.c $(HDR)
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD)

fclean: clean
	rm -f $(OUT)

re: fclean all

.PHONY: all clean fclean re
