#ifndef BOARD_H
#define BOARD_H

#include <stdio.h>

#define BOARD_WIDTH  100
#define BOARD_HEIGHT 30

#define ALIVE_CHAR '#'
#define DEAD_CHAR  '.'

/* cells[y][x]: 0 = dead, 1 = alive */
typedef struct {
    unsigned char cells[BOARD_HEIGHT][BOARD_WIDTH];
} Board;

/* Set every cell to dead. */
void board_init(Board *b);

/* Change one cell. Returns 1 on success, 0 if (x, y) is outside the board. */
int board_set(Board *b, int x, int y, int alive);

/* Read one cell. Returns 0 if (x, y) is outside the board. */
int board_get(const Board *b, int x, int y);

/* Write the board as text to `out`. */
void board_display(const Board *b, FILE *out);

#endif
