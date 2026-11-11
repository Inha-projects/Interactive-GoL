#include <curses.h>
#include <stdio.h>
#include <string.h>
#include "ui.h"
#include "board.h"
#include "shell.h"
#include "stats.h"

#define ESC_KEY     27
#define ERASE_KEY   127
#define TICK_MS     100
#define IDLE_MS     20
#define INPUT_SIZE  256
#define MAX_LINES   64
#define MIN_ROWS    8
#define MIN_COLS    30
#define POPUP_MIN   27
#define HELP_TEXT   "add x y | del x y | compute n | save [file] | stats | help | exit | arrows: scroll | Esc: quit"

typedef struct {
    Board *board;
    Shell sh;
    int view_x;                       /* first board column shown */
    int view_y;                       /* first board row shown */
    int running;                      /* 1 while compute runs */
    char input[INPUT_SIZE];
    int input_len;
    char message[INPUT_SIZE];         /* one line of output */
    char popup[MAX_LINES][INPUT_SIZE];/* several lines of output */
    int popup_count;                  /* 0 when no popup is shown */
} Ui;

static int clamp(int value, int low, int high)
{
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

/* Visible part of the board, from the size of the terminal. */
static int visible_width(void)
{
    return (BOARD_WIDTH < COLS - 2) ? BOARD_WIDTH : COLS - 2;
}

static int visible_height(void)
{
    return (BOARD_HEIGHT < LINES - 6) ? BOARD_HEIGHT : LINES - 6;
}

/* Take the text written by a command (or the startup log) and show it:
   one line goes in the message line, several lines in a popup. */
static void show_output(Ui *ui, FILE *out)
{
    char buf[INPUT_SIZE];
    size_t len;
    int n = 0;

    ui->message[0] = '\0';
    ui->popup_count = 0;
    rewind(out);
    while (n < MAX_LINES && fgets(buf, sizeof buf, out) != NULL) {
        len = strlen(buf);
        while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
            buf[--len] = '\0';
        }
        snprintf(ui->popup[n], INPUT_SIZE, "%s", buf);
        n++;
    }
    if (n == 1) {
        snprintf(ui->message, INPUT_SIZE, "%s", ui->popup[0]);
    } else {
        ui->popup_count = n;
    }
}

static void draw_popup(const Ui *ui)
{
    int lines = ui->popup_count;
    int width = POPUP_MIN;
    int height;
    int top;
    int left;
    int len;
    int i;
    int y;

    if (lines > LINES - 4) {
        lines = LINES - 4;
    }
    for (i = 0; i < lines; i++) {
        len = (int)strlen(ui->popup[i]) + 4;
        if (len > width) {
            width = len;
        }
    }
    if (width > COLS - 2) {
        width = COLS - 2;
    }
    height = lines + 4;
    top = (LINES - height) / 2;
    left = (COLS - width) / 2;

    for (y = 0; y < height; y++) {
        mvhline(top + y, left, ' ', width);
    }
    mvhline(top, left, ACS_HLINE, width);
    mvhline(top + height - 1, left, ACS_HLINE, width);
    mvvline(top, left, ACS_VLINE, height);
    mvvline(top, left + width - 1, ACS_VLINE, height);
    mvaddch(top, left, ACS_ULCORNER);
    mvaddch(top, left + width - 1, ACS_URCORNER);
    mvaddch(top + height - 1, left, ACS_LLCORNER);
    mvaddch(top + height - 1, left + width - 1, ACS_LRCORNER);
    for (i = 0; i < lines; i++) {
        mvaddnstr(top + 1 + i, left + 2, ui->popup[i], width - 4);
    }
    mvaddnstr(top + height - 2, left + 2, "Press any key to close.", width - 4);
}

static void draw(Ui *ui)
{
    int vis_w;
    int vis_h;
    int left;
    int alive;
    int x;
    int y;
    char text[INPUT_SIZE + 64];

    erase();
    if (LINES < MIN_ROWS || COLS < MIN_COLS) {
        snprintf(text, sizeof text, "Terminal too small: need %d x %d, have %d x %d.",
                 MIN_COLS, MIN_ROWS, COLS, LINES);
        mvaddnstr(0, 0, text, COLS - 1);
        refresh();
        return;
    }

    vis_w = visible_width();
    vis_h = visible_height();
    ui->view_x = clamp(ui->view_x, 0, BOARD_WIDTH - vis_w);
    ui->view_y = clamp(ui->view_y, 0, BOARD_HEIGHT - vis_h);
    left = (COLS - (vis_w + 2)) / 2;

    /* Status line */
    alive = count_alive(ui->board);
    snprintf(text, sizeof text, "Game of Life   gen %d   population %d   %s",
             ui->sh.stats.generation, alive, ui->running ? "running" : "idle");
    if (vis_w < BOARD_WIDTH || vis_h < BOARD_HEIGHT) {
        strncat(text, "   arrows scroll", sizeof text - strlen(text) - 1);
    }
    mvaddnstr(0, 0, text, COLS - 1);

    /* Board frame, rows 1 to vis_h + 2 */
    mvaddch(1, left, ACS_ULCORNER);
    mvhline(1, left + 1, ACS_HLINE, vis_w);
    mvaddch(1, left + vis_w + 1, ACS_URCORNER);
    mvaddch(vis_h + 2, left, ACS_LLCORNER);
    mvhline(vis_h + 2, left + 1, ACS_HLINE, vis_w);
    mvaddch(vis_h + 2, left + vis_w + 1, ACS_LRCORNER);
    for (y = 0; y < vis_h; y++) {
        mvaddch(2 + y, left, ACS_VLINE);
        mvaddch(2 + y, left + vis_w + 1, ACS_VLINE);
        for (x = 0; x < vis_w; x++) {
            mvaddch(2 + y, left + 1 + x,
                    board_get(ui->board, ui->view_x + x, ui->view_y + y)
                        ? ALIVE_CHAR : ' ');
        }
    }

    /* Message line, input box, help line */
    mvaddnstr(LINES - 3, 0, ui->message, COLS - 1);
    snprintf(text, sizeof text, "> %s", ui->input);
    mvaddnstr(LINES - 2, 0, text, COLS - 1);
    mvaddnstr(LINES - 1, 0, HELP_TEXT, COLS - 1);

    if (ui->popup_count > 0) {
        draw_popup(ui);
    }
    move(LINES - 2, clamp(2 + ui->input_len, 0, COLS - 1));
    refresh();
}

/* Called after each generation of `compute`: draw the board, wait,
   and stop if Esc was pressed. */
static int on_tick(void *data, const Board *b, int generation)
{
    Ui *ui = (Ui *)data;

    (void)b;
    (void)generation;
    draw(ui);
    napms(TICK_MS);
    return getch() == ESC_KEY;
}

/* Run the typed line. Returns 0 when the command was `exit`. */
static int run_command(Ui *ui)
{
    char line[INPUT_SIZE];
    FILE *out;
    int keep_running;

    snprintf(line, sizeof line, "%s", ui->input);
    ui->input[0] = '\0';
    ui->input_len = 0;

    out = tmpfile();
    if (out == NULL) {
        snprintf(ui->message, INPUT_SIZE, "Cannot capture the output of the command.");
        return 1;
    }
    ui->sh.out = out;
    ui->running = 1;
    keep_running = shell_execute(&ui->sh, line);
    ui->running = 0;
    show_output(ui, out);
    fclose(out);
    return keep_running;
}

void ui_run(Board *b, char *save_path, FILE *startup)
{
    Ui ui;
    int ch;
    int quit = 0;

    memset(&ui, 0, sizeof ui);
    ui.board = b;
    shell_init(&ui.sh, b, save_path, stdout);
    ui.sh.live = 1;
    ui.sh.on_tick = on_tick;
    ui.sh.data = &ui;

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    set_escdelay(25);

    if (startup != NULL) {
        show_output(&ui, startup);
        fclose(startup);
    }
    while (!quit) {
        draw(&ui);
        ch = getch();
        if (ch == ERR) {
            napms(IDLE_MS);
            continue;
        }
        if (ch == KEY_RESIZE) {
            continue;
        }
        if (ui.popup_count > 0) {
            ui.popup_count = 0;
            continue;
        }
        if (ch == ESC_KEY) {
            break;
        }
        if (ch == KEY_LEFT) {
            ui.view_x--;
        } else if (ch == KEY_RIGHT) {
            ui.view_x++;
        } else if (ch == KEY_UP) {
            ui.view_y--;
        } else if (ch == KEY_DOWN) {
            ui.view_y++;
        } else if (ch == '\n' || ch == '\r' || ch == KEY_ENTER) {
            if (!run_command(&ui)) {
                quit = 1;
            }
        } else if (ch == KEY_BACKSPACE || ch == ERASE_KEY || ch == '\b') {
            if (ui.input_len > 0) {
                ui.input_len--;
                ui.input[ui.input_len] = '\0';
            }
        } else if (ch >= 32 && ch < 127 && ui.input_len < INPUT_SIZE - 1) {
            ui.input[ui.input_len] = (char)ch;
            ui.input_len++;
            ui.input[ui.input_len] = '\0';
        }
    }
    endwin();
}
