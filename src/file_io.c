#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "file_io.h"

#define LINE_SIZE 256

static void strip_newline(char *line)
{
    int len = strlen(line);

    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
        line[len - 1] = '\0';
        len--;
    }
}

int board_save(const Board *b, const char *path, FILE *out)
{
    FILE *file;
    int x;
    int y;

    file = fopen(path, "w");
    if (file == NULL) {
        fprintf(out, "Cannot write '%s': %s\n", path, strerror(errno));
        return 0;
    }
    for (y = 0; y < BOARD_HEIGHT; y++) {
        for (x = 0; x < BOARD_WIDTH; x++) {
            if (board_get(b, x, y)) {
                fputc(ALIVE_CHAR, file);
            } else {
                fputc(DEAD_CHAR, file);
            }
        }
        fputc('\n', file);
    }
    fclose(file);
    return 1;
}

static int read_grid(FILE *file, Board *b, const char *path, FILE *out)
{
    char line[LINE_SIZE];
    int x;
    int y;

    for (y = 0; y < BOARD_HEIGHT; y++) {
        if (fgets(line, LINE_SIZE, file) == NULL) {
            fprintf(out, "Invalid file '%s': expected %d lines, found %d.\n",
                    path, BOARD_HEIGHT, y);
            return 0;
        }
        strip_newline(line);
        if (strlen(line) != BOARD_WIDTH) {
            fprintf(out, "Invalid file '%s': line %d must have %d characters.\n",
                    path, y + 1, BOARD_WIDTH);
            return 0;
        }
        for (x = 0; x < BOARD_WIDTH; x++) {
            if (line[x] == ALIVE_CHAR) {
                board_set(b, x, y, 1);
            } else if (line[x] == DEAD_CHAR) {
                board_set(b, x, y, 0);
            } else {
                fprintf(out, "Invalid file '%s': unknown character at line %d, column %d.\n",
                        path, y + 1, x + 1);
                return 0;
            }
        }
    }
    while (fgets(line, LINE_SIZE, file) != NULL) {
        strip_newline(line);
        if (line[0] != '\0') {
            fprintf(out, "Invalid file '%s': more than %d lines.\n", path, BOARD_HEIGHT);
            return 0;
        }
    }
    return 1;
}

int board_load(Board *b, const char *path, FILE *out)
{
    FILE *file;
    Board loaded;
    int ok;

    file = fopen(path, "r");
    if (file == NULL) {
        fprintf(out, "Cannot open '%s': %s\n", path, strerror(errno));
        return 0;
    }
    board_init(&loaded);
    ok = read_grid(file, &loaded, path, out);
    fclose(file);
    if (ok) {
        *b = loaded;
    }
    return ok;
}
