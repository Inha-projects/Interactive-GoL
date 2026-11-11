#ifndef SHELL_H
#define SHELL_H

#include "board.h"

#define SAVE_PATH_SIZE    256
#define DEFAULT_SAVE_FILE "game_of_life.save"

/* Read and run commands until `exit` or the end of the input.
   save_path is the current save file, in a buffer of SAVE_PATH_SIZE
   characters. An empty string means there is no current save file. */
void shell_run(Board *b, char *save_path);

#endif
