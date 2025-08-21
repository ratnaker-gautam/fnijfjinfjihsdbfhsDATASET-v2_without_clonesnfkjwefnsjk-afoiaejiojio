//LLAMA2-13B DATASET v1.0 Category: Game ; Style: configurable
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <utime.h>

#define MAX_LINE_LEN 1024
#define MAX_CONFIG_LEN 1024
#define MAX_ARGS 64

#define CONFIG_FILE "config.txt"

typedef struct {
    char *name;
    char *value;
} config_t;

config_t config[MAX_CONFIG_LEN];
int num_config = 0;

void load_config(void) {
    FILE *cfg_file = fopen(CONFIG_FILE, "r");
    if (cfg_file == NULL) {
        perror("Failed to open config file");
        return;
    }

    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, cfg_file) != NULL) {
        if (line[0] == '#') continue;
        char *eq = strchr(line, '=');
        if (eq == NULL) {
            printf("Invalid config line: %s\n", line);
            continue;
        }

        *eq = '\0';
        config[num_config].name = line;
        config[num_config].value = eq + 1;
        num_config++;
    }

    fclose(cfg_file);
}

void set_config(char *name, char *value) {
    int i;
    for (i = 0; i < num_config; i++) {
        if (strcmp(config[i].name, name) == 0) {
            config[i].value = value;
            break;
        }
    }

    if (i == num_config) {
        printf("Unknown config key: %s\n", name);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <config_key>\n", argv[0]);
        return 1;
    }

    char *key = argv[1];
    char *value = NULL;

    set_config(key, &value);

    if (value == NULL) {
        printf("Config key not found: %s\n", key);
        return 1;
    }

    printf("Config value: %s\n", value);

    return 0;
}