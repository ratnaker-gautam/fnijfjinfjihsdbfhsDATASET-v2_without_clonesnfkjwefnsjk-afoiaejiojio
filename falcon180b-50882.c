//Falcon-180B DATASET v1.0 Category: System administration ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_ARGUMENTS 5
#define MAX_COMMAND_LENGTH 20
#define MAX_ARGUMENT_LENGTH 50

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    char arguments[MAX_ARGUMENTS][MAX_ARGUMENT_LENGTH];
    int num_arguments;
} command_t;

int main() {
    char input[100];
    command_t commands[MAX_COMMANDS];
    int num_commands = 0;

    printf("Welcome to the command interpreter!\n");
    while (1) {
        printf("Enter a command (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        if (strcmp(input, "exit") == 0) {
            break;
        }
        command_t new_command;
        strcpy(new_command.command, input);
        int num_arguments = 0;
        char *token = strtok(input, " ");
        while (token!= NULL) {
            if (num_arguments >= MAX_ARGUMENTS) {
                printf("Error: too many arguments for command '%s'\n", new_command.command);
                continue;
            }
            strcpy(new_command.arguments[num_arguments], token);
            num_arguments++;
            token = strtok(NULL, " ");
        }
        new_command.num_arguments = num_arguments;
        if (num_commands >= MAX_COMMANDS) {
            printf("Error: too many commands\n");
            continue;
        }
        commands[num_commands] = new_command;
        num_commands++;
    }

    for (int i = 0; i < num_commands; i++) {
        printf("Command %d: %s\n", i+1, commands[i].command);
        for (int j = 0; j < commands[i].num_arguments; j++) {
            printf("  Argument %d: %s\n", j+1, commands[i].arguments[j]);
        }
    }

    return 0;
}