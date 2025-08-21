//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 100
#define MAX_ARGUMENTS 100
#define MAX_ARG_LENGTH 100

typedef struct {
    char *command;
    char **arguments;
    int arguments_count;
} command_t;

void read_commands(command_t commands[], int *commands_count) {
    FILE *file = fopen("commands.txt", "r");

    if (file == NULL) {
        printf("Error: could not open commands.txt\n");
        exit(1);
    }

    char line[MAX_ARG_LENGTH];
    while (fgets(line, MAX_ARG_LENGTH, file)!= NULL) {
        char *command = strtok(line, " ");
        if (command == NULL) {
            continue;
        }

        command_t new_command;
        new_command.command = strdup(command);
        new_command.arguments = malloc(MAX_ARGUMENTS * sizeof(char *));
        new_command.arguments_count = 0;

        char *argument = strtok(NULL, " ");
        while (argument!= NULL) {
            if (new_command.arguments_count >= MAX_ARGUMENTS) {
                printf("Error: too many arguments for command '%s'\n", new_command.command);
                exit(1);
            }

            new_command.arguments[new_command.arguments_count] = strdup(argument);
            new_command.arguments_count++;

            argument = strtok(NULL, " ");
        }

        if (new_command.arguments_count == 0) {
            free(new_command.command);
            free(new_command.arguments);
            continue;
        }

        commands[*commands_count] = new_command;
        (*commands_count)++;
    }

    fclose(file);
}

int main() {
    int commands_count = 0;
    command_t commands[MAX_COMMANDS];

    read_commands(commands, &commands_count);

    char input[MAX_ARG_LENGTH];
    while (1) {
        printf("> ");
        fgets(input, MAX_ARG_LENGTH, stdin);

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        int i;
        for (i = 0; i < commands_count; i++) {
            if (strcmp(command, commands[i].command) == 0) {
                int j;
                for (j = 0; j < commands[i].arguments_count; j++) {
                    printf("%s ", commands[i].arguments[j]);
                }
                printf("\n");
                break;
            }
        }

        if (i == commands_count) {
            printf("Command not found\n");
        }
    }

    return 0;
}