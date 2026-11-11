#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include "board.h"
#include "stats.h"

#define SAVE_PATH_SIZE    256
#define DEFAULT_SAVE_FILE "game_of_life.save"

/* Called after each generation of `compute`. Return 1 to stop the computation. */
typedef int (*TickHook)(void *data, const Board *b, int generation);

typedef struct {
    Board *board;
    Stats stats;
    char *save_path;   /* buffer of SAVE_PATH_SIZE characters, "" if none */
    FILE *out;         /* where the output of the commands goes */
    int live;          /* 1 when the caller draws the board itself */
    TickHook on_tick;  /* optional, may be NULL */
    void *data;        /* passed to on_tick */
} Shell;

/* Prepare a shell on the board. Output goes to `out`. */
void shell_init(Shell *sh, Board *b, char *save_path, FILE *out);

/* Run one command line (it is modified). Returns 0 when the command was
   `exit`, 1 otherwise. */
int shell_execute(Shell *sh, char *line);

/* Read and run commands from stdin until `exit` or the end of the input. */
void shell_run(Board *b, char *save_path);

#endif
