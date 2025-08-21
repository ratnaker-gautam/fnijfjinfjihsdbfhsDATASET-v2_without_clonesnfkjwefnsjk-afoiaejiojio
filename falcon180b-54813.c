//Falcon-180B DATASET v1.0 Category: System administration ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 50
#define MAX_ARGUMENTS 10
#define MAX_ARGUMENT_LENGTH 50

typedef struct {
    char *command;
    char **arguments;
    int argument_count;
} Command;

int main() {
    char input[MAX_COMMAND_LENGTH];
    Command commands[MAX_COMMANDS];
    int command_count = 0;

    printf("Welcome to the happy command prompt!\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        Command *command = &commands[command_count];
        command->command = strdup(token);
        command->argument_count = 0;
        command->arguments = malloc(MAX_ARGUMENTS * sizeof(char *));

        char *argument = strtok(NULL, " ");
        while (argument!= NULL) {
            if (command->argument_count >= MAX_ARGUMENTS) {
                printf("Error: Too many arguments.\n");
                break;
            }

            if (strlen(argument) >= MAX_ARGUMENT_LENGTH) {
                printf("Error: Argument is too long.\n");
                break;
            }

            command->arguments[command->argument_count] = strdup(argument);
            command->argument_count++;

            argument = strtok(NULL, " ");
        }

        command_count++;
    }

    return 0;
}