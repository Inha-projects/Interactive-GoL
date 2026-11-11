#ifndef STATS_H
#define STATS_H

#include <stdio.h>
#include "board.h"

/* Information about the session that cannot be read from the board. */
typedef struct {
    int generation;    /* ticks computed since the program started */
    int start_alive;   /* alive cells when the program started */
} Stats;

/* Number of alive cells on the board. */
int count_alive(const Board *b);

/* Start a session: generation 0, with the board as it is now. */
void stats_init(Stats *s, const Board *b);

/* Write the report to `out`. save_path is the current save file ("" if none). */
void stats_display(const Stats *s, const Board *b, const char *save_path, FILE *out);

#endif
