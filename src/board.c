#include <stdio.h>
#include "board.h"

static int in_board(int x, int y)
{
    return x >= 0 && x < BOARD_WIDTH && y >= 0 && y < BOARD_HEIGHT;
}

void board_init(Board *b)
{
    int x;
    int y;

    for (y = 0; y < BOARD_HEIGHT; y++) {
        for (x = 0; x < BOARD_WIDTH; x++) {
            b->cells[y][x] = 0;
        }
    }
}

int board_set(Board *b, int x, int y, int alive)
{
    if (!in_board(x, y)) {
        return 0;
    }
    if (alive) {
        b->cells[y][x] = 1;
    } else {
        b->cells[y][x] = 0;
    }
    return 1;
}

int board_get(const Board *b, int x, int y)
{
    if (!in_board(x, y)) {
        return 0;
    }
    return b->cells[y][x];
}

void board_display(const Board *b, FILE *out)
{
    int x;
    int y;

    for (y = 0; y < BOARD_HEIGHT; y++) {
        for (x = 0; x < BOARD_WIDTH; x++) {
            if (board_get(b, x, y)) {
                fputc(ALIVE_CHAR, out);
            } else {
                fputc(DEAD_CHAR, out);
            }
        }
        fputc('\n', out);
    }
}
