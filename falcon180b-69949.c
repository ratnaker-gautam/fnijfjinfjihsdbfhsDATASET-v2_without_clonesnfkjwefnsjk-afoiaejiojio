//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 100
#define MAX_PARAMS 20
#define MAX_VALUE_LENGTH 50

typedef struct {
    char *command;
    char *params[MAX_PARAMS];
    int num_params;
} command_t;

int num_commands = 0;
command_t commands[MAX_COMMANDS];

void add_command(char *command, int num_params, char *params[]) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Too many commands.\n");
        return;
    }

    commands[num_commands].command = strdup(command);
    commands[num_commands].num_params = num_params;

    for (int i = 0; i < num_params; i++) {
        commands[num_commands].params[i] = strdup(params[i]);
    }

    num_commands++;
}

void execute_command(char *command) {
    for (int i = 0; i < num_commands; i++) {
        if (strcmp(commands[i].command, command) == 0) {
            printf("Executing command: %s\n", commands[i].command);

            for (int j = 0; j < commands[i].num_params; j++) {
                printf("  Parameter %d: %s\n", j + 1, commands[i].params[j]);
            }

            break;
        }
    }
}

int main() {
    add_command("turn on lights", 0, NULL);
    add_command("turn off lights", 0, NULL);
    add_command("set temperature", 1, (char *[]) {"value"});
    add_command("lock doors", 0, NULL);
    add_command("unlock doors", 0, NULL);

    while (1) {
        char input[MAX_VALUE_LENGTH];
        printf("Enter command: ");
        fgets(input, MAX_VALUE_LENGTH, stdin);

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        execute_command(command);
    }

    return 0;
}