//Falcon-180B DATASET v1.0 Category: System administration ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 10

typedef struct {
    char *command;
    void (*function)(char **);
} command_t;

int num_commands = 0;
command_t commands[MAX_COMMANDS];

void add_command(char *command, void (*function)(char **)) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Maximum number of commands reached.\n");
        return;
    }

    commands[num_commands].command = strdup(command);
    commands[num_commands].function = function;

    num_commands++;
}

int execute_command(char *command) {
    for (int i = 0; i < num_commands; i++) {
        if (strcmp(commands[i].command, command) == 0) {
            (*commands[i].function)(&command);
            return 1;
        }
    }

    printf("Error: Unknown command.\n");
    return 0;
}

void help_command(char **args) {
    printf("Available commands:\n");
    for (int i = 0; i < num_commands; i++) {
        printf("%s\n", commands[i].command);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <command>\n", argv[0]);
        return 1;
    }

    char *command = argv[1];

    execute_command(command);

    return 0;
}