#include <stdio.h>
#include <string.h>
#include "board.h"
#include "file_io.h"
#include "shell.h"

int main(int argc, char **argv)
{
    Board board;
    char save_path[SAVE_PATH_SIZE] = "";

    if (argc > 2) {
        printf("Usage: %s [file]\n", argv[0]);
        return 1;
    }
    board_init(&board);
    if (argc == 2) {
        if (strlen(argv[1]) >= SAVE_PATH_SIZE) {
            printf("File name too long.\n");
            return 1;
        }
        strcpy(save_path, argv[1]);
        if (!board_load(&board, save_path)) {
            printf("Starting with an empty board.\n");
        }
    }
    shell_run(&board, save_path);
    return 0;
}
