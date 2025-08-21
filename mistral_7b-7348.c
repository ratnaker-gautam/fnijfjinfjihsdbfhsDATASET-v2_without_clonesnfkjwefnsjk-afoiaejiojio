//MISTRAL-7B DATASET v1.0 Category: Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct Config {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Config;

int read_config_file(const char *filename, Config configs[], int max_configs) {
    FILE *file = fopen(filename, "r");
    int num_configs = 0;

    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    while (fgets(configs[num_configs].key, MAX_KEY_LENGTH, file) != NULL) {
        char *equal = strchr(configs[num_configs].key, '=');

        if (equal == NULL) {
            fprintf(stderr, "Invalid format: %s\n", configs[num_configs].key);
            break;
        }

        *equal = '\0';
        equal++;

        strncpy(configs[num_configs].value, equal, MAX_VALUE_LENGTH);
        num_configs++;

        if (num_configs >= max_configs) {
            fprintf(stderr, "Max configs reached\n");
            break;
        }
    }

    fclose(file);
    return num_configs;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <config_file>\n", argv[0]);
        return 1;
    }

    Config configs[128];
    int num_configs = read_config_file(argv[1], configs, sizeof(configs) / sizeof(Config));

    if (num_configs < 0) {
        perror("Error reading config file");
        return 1;
    }

    printf("Loaded %d configs:\n", num_configs);

    for (int i = 0; i < num_configs; i++) {
        printf("%s = %s\n", configs[i].key, configs[i].value);
    }

    return 0;
}