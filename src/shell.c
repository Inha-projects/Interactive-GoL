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

static int parse_coords(const Shell *sh, char **words, int *x, int *y)
{
    if (!parse_int(words[1], x) || !parse_int(words[2], y)) {
        fprintf(sh->out, "x and y must be integers.\n");
        return 0;
    }
    if (*x < 0 || *x >= BOARD_WIDTH || *y < 0 || *y >= BOARD_HEIGHT) {
        fprintf(sh->out, "x must be between 0 and %d, y between 0 and %d.\n",
                BOARD_WIDTH - 1, BOARD_HEIGHT - 1);
        return 0;
    }
    return 1;
}

static void cmd_add(Shell *sh, int count, char **words)
{
    int x;
    int y;

    if (count != 3) {
        fprintf(sh->out, "Usage: add [x] [y]\n");
        return;
    }
    if (parse_coords(sh, words, &x, &y)) {
        board_set(sh->board, x, y, 1);
    }
}

static void cmd_del(Shell *sh, int count, char **words)
{
    int x;
    int y;

    if (count != 3) {
        fprintf(sh->out, "Usage: del [x] [y]\n");
        return;
    }
    if (parse_coords(sh, words, &x, &y)) {
        board_set(sh->board, x, y, 0);
    }
}

static void cmd_display(const Shell *sh, int count)
{
    if (count != 1) {
        fprintf(sh->out, "Usage: display\n");
        return;
    }
    if (sh->live) {
        fprintf(sh->out, "The board is already on screen.\n");
        return;
    }
    board_display(sh->board, sh->out);
}

static void cmd_compute(Shell *sh, int count, char **words)
{
    int ticks;
    int i;

    if (count != 2) {
        fprintf(sh->out, "Usage: compute [x]\n");
        return;
    }
    if (!parse_int(words[1], &ticks) || ticks < 1) {
        fprintf(sh->out, "The number of ticks must be an integer of at least 1.\n");
        return;
    }
    for (i = 0; i < ticks; i++) {
        board_tick(sh->board);
        sh->stats.generation++;
        if (sh->on_tick != NULL &&
            sh->on_tick(sh->data, sh->board, sh->stats.generation)) {
            fprintf(sh->out, "Stopped after %d generations.\n", i + 1);
            return;
        }
    }
}

static void cmd_save(Shell *sh, int count, char **words)
{
    const char *path;

    if (count > 2) {
        fprintf(sh->out, "Usage: save [file]\n");
        return;
    }
    if (count == 2) {
        path = words[1];
    } else if (sh->save_path[0] != '\0') {
        path = sh->save_path;
    } else {
        path = DEFAULT_SAVE_FILE;
    }
    if (strlen(path) >= SAVE_PATH_SIZE) {
        fprintf(sh->out, "File name too long.\n");
        return;
    }
    if (board_save(sh->board, path, sh->out)) {
        fprintf(sh->out, "Board saved to '%s'.\n", path);
        if (path != sh->save_path) {
            strcpy(sh->save_path, path);
        }
    }
}

static void cmd_stats(const Shell *sh, int count)
{
    if (count != 1) {
        fprintf(sh->out, "Usage: stats\n");
        return;
    }
    stats_display(&sh->stats, sh->board, sh->save_path, sh->out);
}

static void cmd_help(const Shell *sh, int count)
{
    FILE *out = sh->out;

    if (count != 1) {
        fprintf(out, "Usage: help\n");
        return;
    }
    fprintf(out, "Commands:\n");
    fprintf(out, "  add [x] [y]   Bring the cell at (x, y) to life\n");
    fprintf(out, "  del [x] [y]   Remove the cell at (x, y)\n");
    fprintf(out, "  display       Print the board\n");
    fprintf(out, "  compute [x]   Simulate x ticks\n");
    fprintf(out, "  save [file]   Save the board (the file is optional)\n");
    fprintf(out, "  stats         Print a report about the board\n");
    fprintf(out, "  help          List the commands\n");
    fprintf(out, "  exit          Quit the program\n");
    fprintf(out, "x goes from 0 to %d, y from 0 to %d, (0, 0) is the top-left corner.\n",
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

void shell_init(Shell *sh, Board *b, char *save_path, FILE *out)
{
    sh->board = b;
    sh->save_path = save_path;
    sh->out = out;
    sh->live = 0;
    sh->on_tick = NULL;
    sh->data = NULL;
    stats_init(&sh->stats, b);
}

int shell_execute(Shell *sh, char *line)
{
    char *words[MAX_WORDS];
    int count;

    count = split_line(line, words);
    if (count == 0) {
        return 1;
    }
    if (strcmp(words[0], "add") == 0) {
        cmd_add(sh, count, words);
    } else if (strcmp(words[0], "del") == 0) {
        cmd_del(sh, count, words);
    } else if (strcmp(words[0], "display") == 0) {
        cmd_display(sh, count);
    } else if (strcmp(words[0], "compute") == 0) {
        cmd_compute(sh, count, words);
    } else if (strcmp(words[0], "save") == 0) {
        cmd_save(sh, count, words);
    } else if (strcmp(words[0], "stats") == 0) {
        cmd_stats(sh, count);
    } else if (strcmp(words[0], "help") == 0) {
        cmd_help(sh, count);
    } else if (strcmp(words[0], "exit") == 0) {
        if (count != 1) {
            fprintf(sh->out, "Usage: exit\n");
        } else {
            return 0;
        }
    } else {
        fprintf(sh->out, "Unknown command. Type 'help' to list the commands.\n");
    }
    return 1;
}

void shell_run(Board *b, char *save_path)
{
    char line[LINE_SIZE];
    Shell sh;

    shell_init(&sh, b, save_path, stdout);
    while (1) {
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
        if (!shell_execute(&sh, line)) {
            break;
        }
    }
}
