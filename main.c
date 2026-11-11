#include <stdio.h>
#include <string.h>
#include "board.h"
#include "file_io.h"
#include "shell.h"
#include "ui.h"

int main(int argc, char **argv)
{
    Board board;
    char save_path[SAVE_PATH_SIZE] = "";
    const char *file = NULL;
    FILE *log = stdout;
    int use_ncurses = 0;
    int i;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-n") == 0) {
            use_ncurses = 1;
        } else if (file == NULL) {
            file = argv[i];
        } else {
            printf("Usage: %s [-n] [file]\n", argv[0]);
            return 1;
        }
    }
    if (file != NULL && strlen(file) >= SAVE_PATH_SIZE) {
        printf("File name too long.\n");
        return 1;
    }

    /* With -n, load messages are kept and shown on the screen. */
    if (use_ncurses) {
        FILE *captured = tmpfile();

        if (captured != NULL) {
            log = captured;
        }
    }
    board_init(&board);
    if (file != NULL) {
        strcpy(save_path, file);
        if (!board_load(&board, save_path, log)) {
            fprintf(log, "Starting with an empty board.\n");
        }
    }
    if (use_ncurses) {
        ui_run(&board, save_path, log == stdout ? NULL : log);
    } else {
        shell_run(&board, save_path);
    }
    return 0;
}
