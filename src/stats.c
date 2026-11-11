#include <stdio.h>
#include "stats.h"
#include "life.h"
#include "shell.h"

int count_alive(const Board *b)
{
    int count = 0;
    int x;
    int y;

    for (y = 0; y < BOARD_HEIGHT; y++) {
        for (x = 0; x < BOARD_WIDTH; x++) {
            count += board_get(b, x, y);
        }
    }
    return count;
}

void stats_init(Stats *s, const Board *b)
{
    s->generation = 0;
    s->start_alive = count_alive(b);
}

static void display_board(const char *save_path)
{
    printf("Board\n");
    printf("  Size:         %d x %d (%d cells)\n",
           BOARD_WIDTH, BOARD_HEIGHT, BOARD_WIDTH * BOARD_HEIGHT);
    printf("  Edges:        wrapped\n");
    if (save_path[0] != '\0') {
        printf("  Save file:    %s\n", save_path);
    } else {
        printf("  Save file:    none (save will use %s)\n", DEFAULT_SAVE_FILE);
    }
}

static void display_population(const Stats *s, const Board *b)
{
    int total = BOARD_WIDTH * BOARD_HEIGHT;
    int alive = count_alive(b);

    printf("Population\n");
    printf("  Generation:   %d\n", s->generation);
    printf("  Alive cells:  %d (%.2f%% of the board)\n",
           alive, 100.0 * alive / total);
    printf("  Dead cells:   %d\n", total - alive);
    printf("  At start:     %d alive (%+d since)\n",
           s->start_alive, alive - s->start_alive);
}

static void display_position(const Board *b)
{
    int min_x = BOARD_WIDTH;
    int max_x = -1;
    int min_y = BOARD_HEIGHT;
    int max_y = -1;
    int x;
    int y;

    for (y = 0; y < BOARD_HEIGHT; y++) {
        for (x = 0; x < BOARD_WIDTH; x++) {
            if (board_get(b, x, y)) {
                if (x < min_x) {
                    min_x = x;
                }
                if (x > max_x) {
                    max_x = x;
                }
                if (y < min_y) {
                    min_y = y;
                }
                if (y > max_y) {
                    max_y = y;
                }
            }
        }
    }
    printf("Position of the alive cells\n");
    if (max_x == -1) {
        printf("  No alive cell.\n");
        return;
    }
    printf("  Columns (x):  %d to %d\n", min_x, max_x);
    printf("  Rows (y):     %d to %d\n", min_y, max_y);
}

static void display_next_tick(const Board *b)
{
    int births = 0;
    int deaths = 0;
    int survivors = 0;
    int now;
    int next;
    int x;
    int y;

    for (y = 0; y < BOARD_HEIGHT; y++) {
        for (x = 0; x < BOARD_WIDTH; x++) {
            now = board_get(b, x, y);
            next = cell_next_state(b, x, y);
            if (now && next) {
                survivors++;
            } else if (now && !next) {
                deaths++;
            } else if (!now && next) {
                births++;
            }
        }
    }
    printf("Next tick\n");
    printf("  Births:       %d\n", births);
    printf("  Deaths:       %d\n", deaths);
    printf("  Survivors:    %d\n", survivors);
    if (survivors + deaths == 0) {
        printf("  State:        empty\n");
    } else if (births == 0 && deaths == 0) {
        printf("  State:        stable (the board will not change)\n");
    } else {
        printf("  State:        changing\n");
    }
}

void stats_display(const Stats *s, const Board *b, const char *save_path)
{
    display_board(save_path);
    display_population(s, b);
    display_position(b);
    display_next_tick(b);
}
