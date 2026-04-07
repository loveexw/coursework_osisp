#include <ncurses.h>
#include "config.h"

void ui_loop();

int main() {
    load_config("config.cfg");

    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);

    ui_loop();

    endwin();
    return 0;
}
