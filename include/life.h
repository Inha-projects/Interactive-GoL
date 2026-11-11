#ifndef LIFE_H
#define LIFE_H

#include "board.h"

/* Number of alive cells among the 8 neighbors of (x, y).
   The board is wrapped: a cell on an edge has neighbors on the opposite edge. */
int count_neighbors(const Board *b, int x, int y);

/* State of the cell (x, y) at the next generation, following Conway's
   rules: 1 = alive, 0 = dead. The board is not changed. */
int cell_next_state(const Board *b, int x, int y);

/* Compute one generation. */
void board_tick(Board *b);

/* Compute `ticks` generations. */
void board_compute(Board *b, int ticks);

#endif
