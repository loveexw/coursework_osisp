#include <ncurses.h>
#include "sysinfo.h"
#include "config.h"

void draw_menu_bar(int selected) {
    attron(A_REVERSE);
    mvprintw(0, 0, " File ");
    mvprintw(0, 7, " View ");
    mvprintw(0, 14, " Help ");
    attroff(A_REVERSE);

    mvchgat(0, selected * 7 + 1, 5, A_BOLD, 0, NULL);
}

void popup_view_menu() {
    WINDOW *win = newwin(6, 30, 2, 2);
    box(win, 0, 0);

    mvwprintw(win, 1, 2, "1. CPU Info");
    mvwprintw(win, 2, 2, "2. Memory Info");
    mvwprintw(win, 3, 2, "3. Processes");

    wrefresh(win);

    int ch = wgetch(win);

    if (ch == '1' && config.show_cpu) show_cpu_info();
    if (ch == '2' && config.show_mem) show_mem_info();
    if (ch == '3' && config.show_proc) show_processes();

    delwin(win);
}

void popup_help() {
    WINDOW *win = newwin(5, 40, 3, 5);
    box(win, 0, 0);

    mvwprintw(win, 1, 2, "System Monitor (ncurses)");
    mvwprintw(win, 2, 2, "q - exit from view");

    wrefresh(win);
    wgetch(win);

    delwin(win);
}

void ui_loop() {
    int selected = 0;
    int ch;

    while (1) {
        clear();
        draw_menu_bar(selected);
        refresh();

        ch = getch();

        switch (ch) {
            case KEY_LEFT:
                selected = (selected + 2) % 3;
                break;

            case KEY_RIGHT:
                selected = (selected + 1) % 3;
                break;

            case 10:
                if (selected == 0) return;
                if (selected == 1) popup_view_menu();
                if (selected == 2) popup_help();
                break;

            case 27:
                return;
        }
    }
}
