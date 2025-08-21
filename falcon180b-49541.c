//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 100
#define MAX_COMMAND_LENGTH 20
#define MAX_RESPONSES 100
#define MAX_RESPONSE_LENGTH 50

typedef struct {
    char *command;
    char *response;
} command_t;

int num_commands = 0;
command_t commands[MAX_COMMANDS];

void add_command(char *command, char *response) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Maximum number of commands reached.\n");
        return;
    }

    commands[num_commands].command = strdup(command);
    commands[num_commands].response = strdup(response);

    num_commands++;
}

void handle_command(char *input) {
    int i;
    char *command = strtok(input, " ");

    for (i = 0; i < num_commands; i++) {
        if (strcmp(command, commands[i].command) == 0) {
            printf("%s\n", commands[i].response);
            return;
        }
    }

    printf("Unknown command.\n");
}

int main() {
    add_command("hello", "Hello, world!");
    add_command("goodbye", "Goodbye, world!");

    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        handle_command(input);
    }

    return 0;
}