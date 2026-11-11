#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "shell.h"
#include "life.h"
#include "file_io.h"
#include "stats.h"

#define LINE_SIZE 512
#define MAX_WORDS 8

static int parse_int(const char *text, int *value)
{
    char *end;
    long number;

    number = strtol(text, &end, 10);
    if (end == text || *end != '\0') {
        return 0;
    }
    if (number < INT_MIN || number > INT_MAX) {
        return 0;
    }
    *value = (int)number;
    return 1;
}

static int parse_coords(char **words, int *x, int *y)
{
    if (!parse_int(words[1], x) || !parse_int(words[2], y)) {
        printf("x and y must be integers.\n");
        return 0;
    }
    if (*x < 0 || *x >= BOARD_WIDTH || *y < 0 || *y >= BOARD_HEIGHT) {
        printf("x must be between 0 and %d, y between 0 and %d.\n",
               BOARD_WIDTH - 1, BOARD_HEIGHT - 1);
        return 0;
    }
    return 1;
}

static void cmd_add(Board *b, int count, char **words)
{
    int x;
    int y;

    if (count != 3) {
        printf("Usage: add [x] [y]\n");
        return;
    }
    if (parse_coords(words, &x, &y)) {
        board_set(b, x, y, 1);
    }
}

static void cmd_del(Board *b, int count, char **words)
{
    int x;
    int y;

    if (count != 3) {
        printf("Usage: del [x] [y]\n");
        return;
    }
    if (parse_coords(words, &x, &y)) {
        board_set(b, x, y, 0);
    }
}

static void cmd_display(const Board *b, int count)
{
    if (count != 1) {
        printf("Usage: display\n");
        return;
    }
    board_display(b);
}

static void cmd_compute(Board *b, Stats *stats, int count, char **words)
{
    int ticks;

    if (count != 2) {
        printf("Usage: compute [x]\n");
        return;
    }
    if (!parse_int(words[1], &ticks) || ticks < 1) {
        printf("The number of ticks must be an integer of at least 1.\n");
        return;
    }
    board_compute(b, ticks);
    stats->generation += ticks;
}

static void cmd_save(const Board *b, int count, char **words, char *save_path)
{
    const char *path;

    if (count > 2) {
        printf("Usage: save [file]\n");
        return;
    }
    if (count == 2) {
        path = words[1];
    } else if (save_path[0] != '\0') {
        path = save_path;
    } else {
        path = DEFAULT_SAVE_FILE;
    }
    if (strlen(path) >= SAVE_PATH_SIZE) {
        printf("File name too long.\n");
        return;
    }
    if (board_save(b, path)) {
        printf("Board saved to '%s'.\n", path);
        if (path != save_path) {
            strcpy(save_path, path);
        }
    }
}

static void cmd_stats(const Board *b, const Stats *stats, int count,
                      const char *save_path)
{
    if (count != 1) {
        printf("Usage: stats\n");
        return;
    }
    stats_display(stats, b, save_path);
}

static void cmd_help(int count)
{
    if (count != 1) {
        printf("Usage: help\n");
        return;
    }
    printf("Commands:\n");
    printf("  add [x] [y]   Bring the cell at (x, y) to life\n");
    printf("  del [x] [y]   Remove the cell at (x, y)\n");
    printf("  display       Print the board\n");
    printf("  compute [x]   Simulate x ticks\n");
    printf("  save [file]   Save the board (the file is optional)\n");
    printf("  stats         Print a report about the board\n");
    printf("  help          List the commands\n");
    printf("  exit          Quit the program\n");
    printf("x goes from 0 to %d, y from 0 to %d, (0, 0) is the top-left corner.\n",
           BOARD_WIDTH - 1, BOARD_HEIGHT - 1);
}

static int split_line(char *line, char **words)
{
    int count = 0;
    char *word;

    word = strtok(line, " \t\r\n");
    while (word != NULL && count < MAX_WORDS) {
        words[count] = word;
        count++;
        word = strtok(NULL, " \t\r\n");
    }
    return count;
}

static void skip_rest_of_line(void)
{
    int c;

    c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}

void shell_run(Board *b, char *save_path)
{
    char line[LINE_SIZE];
    char *words[MAX_WORDS];
    Stats stats;
    int count;
    int running = 1;

    stats_init(&stats, b);
    while (running) {
        printf("> ");
        fflush(stdout);
        if (fgets(line, LINE_SIZE, stdin) == NULL) {
            printf("\n");
            break;
        }
        if (strchr(line, '\n') == NULL && strlen(line) == LINE_SIZE - 1) {
            skip_rest_of_line();
            printf("Line too long.\n");
            continue;
        }
        count = split_line(line, words);
        if (count == 0) {
            continue;
        }
        if (strcmp(words[0], "add") == 0) {
            cmd_add(b, count, words);
        } else if (strcmp(words[0], "del") == 0) {
            cmd_del(b, count, words);
        } else if (strcmp(words[0], "display") == 0) {
            cmd_display(b, count);
        } else if (strcmp(words[0], "compute") == 0) {
            cmd_compute(b, &stats, count, words);
        } else if (strcmp(words[0], "save") == 0) {
            cmd_save(b, count, words, save_path);
        } else if (strcmp(words[0], "stats") == 0) {
            cmd_stats(b, &stats, count, save_path);
        } else if (strcmp(words[0], "help") == 0) {
            cmd_help(count);
        } else if (strcmp(words[0], "exit") == 0) {
            if (count != 1) {
                printf("Usage: exit\n");
            } else {
                running = 0;
            }
        } else {
            printf("Unknown command. Type 'help' to list the commands.\n");
        }
    }
}
