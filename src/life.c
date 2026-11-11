#include "life.h"

int count_neighbors(const Board *b, int x, int y)
{
    int count = 0;
    int dx;
    int dy;
    int nx;
    int ny;

    for (dy = -1; dy <= 1; dy++) {
        for (dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) {
                continue;
            }
            nx = (x + dx + BOARD_WIDTH) % BOARD_WIDTH;
            ny = (y + dy + BOARD_HEIGHT) % BOARD_HEIGHT;
            count += board_get(b, nx, ny);
        }
    }
    return count;
}

int cell_next_state(const Board *b, int x, int y)
{
    int neighbors = count_neighbors(b, x, y);

    if (board_get(b, x, y)) {
        return neighbors == 2 || neighbors == 3;
    }
    return neighbors == 3;
}

void board_tick(Board *b)
{
    Board old = *b;
    int x;
    int y;

    for (y = 0; y < BOARD_HEIGHT; y++) {
        for (x = 0; x < BOARD_WIDTH; x++) {
            board_set(b, x, y, cell_next_state(&old, x, y));
        }
    }
}

void board_compute(Board *b, int ticks)
{
    int i;

    for (i = 0; i < ticks; i++) {
        board_tick(b);
    }
}
