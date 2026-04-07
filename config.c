#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "config.h"

Config config = {1,1,1,15,0};

void load_config(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return;

    char key[64], value[64];

    while (fscanf(f, "%63[^=]=%63s\n", key, value) != EOF) {
        if (strcmp(key, "show_cpu") == 0) config.show_cpu = atoi(value);
        else if (strcmp(key, "show_mem") == 0) config.show_mem = atoi(value);
        else if (strcmp(key, "show_proc") == 0) config.show_proc = atoi(value);
        else if (strcmp(key, "max_lines") == 0) config.max_lines = atoi(value);
        else if (strcmp(key, "filter_uid") == 0) config.filter_uid = atoi(value);
    }

    fclose(f);
}
