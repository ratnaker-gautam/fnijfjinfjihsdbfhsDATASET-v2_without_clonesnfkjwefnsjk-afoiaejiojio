//Falcon-180B DATASET v1.0 Category: System administration ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 80
#define MAX_ARGS 10
#define MAX_ARG_LENGTH 80
#define MAX_MESSAGE_LENGTH 200

typedef struct {
    char *command;
    char *message;
} command_t;

command_t commands[MAX_COMMANDS] = {{"hello", "Hello, world! "},
                                    {"time", "Current time: %s"},
                                    {"date", "Current date: %s"},
                                    {"help", "List of available commands: "},
                                    {"quit", "Goodbye! "}};

int num_commands = sizeof(commands) / sizeof(command_t);

void print_help() {
    printf("Available commands:\n");
    for (int i = 0; i < num_commands; i++) {
        printf("%s\n", commands[i].command);
    }
}

void execute_command(char *input, char *output, int max_length) {
    char *command = strtok(input, " ");
    if (command == NULL) {
        return;
    }

    for (int i = 0; i < num_commands; i++) {
        if (strcmp(command, commands[i].command) == 0) {
            char *message = commands[i].message;
            char *token = strtok(message, "%");
            while (token!= NULL) {
                if (isdigit(token[0])) {
                    sprintf(output, message, token);
                } else {
                    strncat(output, token, max_length - strlen(output) - 1);
                }
                token = strtok(NULL, "%");
            }
            return;
        }
    }

    strcpy(output, "Invalid command. ");
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char output[MAX_MESSAGE_LENGTH];

    printf("Welcome to the command line interface!\n");
    printf("Enter 'help' for a list of available commands.\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        execute_command(input, output, MAX_MESSAGE_LENGTH);
        printf("%s\n", output);
    }

    return 0;
}