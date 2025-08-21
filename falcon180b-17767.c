//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_NUM_COMMANDS 100

typedef struct {
    char *command;
    int priority;
} command_t;

int compare_priorities(const void *a, const void *b) {
    int priority_a = ((command_t *)a)->priority;
    int priority_b = ((command_t *)b)->priority;

    if (priority_a > priority_b) {
        return 1;
    } else if (priority_a < priority_b) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int num_commands = 0;
    command_t commands[MAX_NUM_COMMANDS];

    file = fopen("boot_commands.txt", "r");
    if (file == NULL) {
        printf("Error: could not open boot_commands.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (num_commands >= MAX_NUM_COMMANDS) {
            printf("Error: too many commands\n");
            exit(1);
        }

        commands[num_commands].command = strdup(line);
        sscanf(line, "%*s %d", &commands[num_commands].priority);

        num_commands++;
    }

    fclose(file);

    qsort(commands, num_commands, sizeof(command_t), compare_priorities);

    for (int i = 0; i < num_commands; i++) {
        printf("%s\n", commands[i].command);
    }

    for (int i = 0; i < num_commands; i++) {
        free(commands[i].command);
    }

    return 0;
}