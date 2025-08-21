//Falcon-180B DATASET v1.0 Category: System administration ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_ARGUMENTS 10
#define MAX_ARGUMENT_LENGTH 80

typedef struct {
    char *command;
    char **arguments;
    int num_arguments;
} Command;

void execute_command(Command *command) {
    printf("Executing command: %s\n", command->command);
    for (int i = 0; i < command->num_arguments; i++) {
        printf("Argument %d: %s\n", i + 1, command->arguments[i]);
    }
}

int main() {
    Command commands[MAX_COMMANDS];
    int num_commands = 0;
    char input[MAX_ARGUMENT_LENGTH];

    while (num_commands < MAX_COMMANDS) {
        printf("Enter a command (or type 'exit' to quit):\n");
        fgets(input, MAX_ARGUMENT_LENGTH, stdin);
        if (strcmp(input, "exit") == 0) {
            break;
        }

        char *command = strtok(input, " ");
        char **arguments = malloc(sizeof(char *) * MAX_ARGUMENTS);
        int num_arguments = 0;

        while (command!= NULL) {
            arguments[num_arguments] = strdup(command);
            num_arguments++;
            command = strtok(NULL, " ");
        }

        commands[num_commands] = (Command) {
           .command = arguments[0],
           .arguments = arguments,
           .num_arguments = num_arguments
        };
        num_commands++;
    }

    for (int i = 0; i < num_commands; i++) {
        execute_command(&commands[i]);
    }

    return 0;
}