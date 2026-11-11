#ifndef UI_H
#define UI_H

#include <stdio.h>
#include "board.h"

/* Run the full-screen interface (ncurses) until the user quits with
   `exit` or Esc. save_path is the current save file, as in shell_run.
   startup, if not NULL, holds messages to show first (for example a load
   error). It is closed by this function. */
void ui_run(Board *b, char *save_path, FILE *startup);

#endif
