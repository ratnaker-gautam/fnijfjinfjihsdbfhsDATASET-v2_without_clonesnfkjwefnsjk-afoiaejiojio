//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_COMMANDS 100

typedef struct {
    char *name;
    char *value;
} config_t;

config_t configs[MAX_COMMANDS];
int num_configs = 0;

void add_config(char *name, char *value) {
    if (num_configs >= MAX_COMMANDS) {
        printf("Error: Too many configurations\n");
        exit(1);
    }
    configs[num_configs].name = strdup(name);
    configs[num_configs].value = strdup(value);
    num_configs++;
}

void print_configs() {
    printf("Configurations:\n");
    for (int i = 0; i < num_configs; i++) {
        printf("%s = %s\n", configs[i].name, configs[i].value);
    }
}

int main() {
    char line[MAX_LINE_SIZE];
    char *name, *value;
    while (fgets(line, MAX_LINE_SIZE, stdin)!= NULL) {
        if (strlen(line) == 0 || line[0] == '#') {
            continue;
        }
        name = strtok(line, " =\t");
        value = strtok(NULL, " =\t");
        if (name == NULL || value == NULL) {
            printf("Error: Invalid configuration\n");
            continue;
        }
        add_config(name, value);
    }
    print_configs();
    return 0;
}