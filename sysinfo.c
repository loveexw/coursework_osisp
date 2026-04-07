#include <ncurses.h>
#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include "sysinfo.h"
#include "config.h"

extern int get_pid_from_asm();

int get_uid_of_process(int pid) {
    char path[64];
    sprintf(path, "/proc/%d/status", pid);

    FILE *f = fopen(path, "r");
    if (!f) return -1;

    char line[256];
    int uid = -1;

    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "Uid:", 4) == 0) {
            sscanf(line, "Uid:\t%d", &uid);
            break;
        }
    }

    fclose(f);
    return uid;
}

void show_cpu_info() {
    FILE *f = fopen("/proc/cpuinfo", "r");
    char line[256];

    nodelay(stdscr, TRUE);

    while (1) {
        clear();
        mvprintw(0, 2, "CPU INFO (q - exit)");

        rewind(f);
        int y = 1;

        while (fgets(line, sizeof(line), f) && y < config.max_lines) {
            mvprintw(y++, 2, "%s", line);
        }

        refresh();
        if (getch() == 'q') break;
        usleep(500000);
    }

    fclose(f);
    nodelay(stdscr, FALSE);
}

void show_mem_info() {
    FILE *f = fopen("/proc/meminfo", "r");
    char line[256];

    nodelay(stdscr, TRUE);

    while (1) {
        clear();
        mvprintw(0, 2, "MEMORY INFO (q - exit)");

        rewind(f);
        int y = 1;

        while (fgets(line, sizeof(line), f) && y < config.max_lines) {
            mvprintw(y++, 2, "%s", line);
        }

        refresh();
        if (getch() == 'q') break;
        usleep(500000);
    }

    fclose(f);
    nodelay(stdscr, FALSE);
}

void show_processes() {
    DIR *dir;
    struct dirent *entry;

    nodelay(stdscr, TRUE);

    while (1) {
        dir = opendir("/proc");
        clear();
        mvprintw(0, 2, "PROCESSES (q - exit)");

        int y = 1;

        while ((entry = readdir(dir)) && y < config.max_lines) {
            int pid = atoi(entry->d_name);
            if (pid > 0) {
                if (config.filter_uid && get_uid_of_process(pid) != getuid())
                    continue;

                mvprintw(y++, 2, "PID: %d", pid);
            }
        }

        closedir(dir);

        mvprintw(y + 1, 2, "ASM PID: %d", get_pid_from_asm());
        refresh();

        if (getch() == 'q') break;
        usleep(500000);
    }

    nodelay(stdscr, FALSE);
}
