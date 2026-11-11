#ifndef FILE_IO_H
#define FILE_IO_H

#include <stdio.h>
#include "board.h"

/* Both functions return 1 on success. On error they write a message
   to `out` and return 0. */

/* Write the board to a file. The file is created or overwritten. */
int board_save(const Board *b, const char *path, FILE *out);

/* Read the board from a file. The board is not changed on error. */
int board_load(Board *b, const char *path, FILE *out);

#endif
