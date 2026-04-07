#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    int show_cpu;
    int show_mem;
    int show_proc;
    int max_lines;
    int filter_uid;
} Config;

extern Config config;

void load_config(const char *filename);

#endif
