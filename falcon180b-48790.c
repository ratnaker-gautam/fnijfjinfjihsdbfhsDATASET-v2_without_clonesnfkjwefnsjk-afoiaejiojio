//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

typedef struct {
    char **arguments;
    int argument_count;
} command_t;

void execute_command(command_t *command) {
    if (command->argument_count == 0) {
        printf("No arguments provided for command.\n");
        return;
    }

    char *program = command->arguments[0];
    pid_t pid = fork();

    if (pid == -1) {
        printf("Failed to fork process.\n");
        return;
    } else if (pid == 0) {
        execvp(program, command->arguments);
        perror("execvp");
        exit(1);
    } else {
        wait(NULL);
    }
}

void print_prompt(void) {
    printf("> ");
}

int main(void) {
    char input_buffer[MAX_COMMAND_LENGTH];
    command_t current_command;

    current_command.arguments = malloc(MAX_ARGUMENTS * sizeof(char *));
    current_command.argument_count = 0;

    while (1) {
        print_prompt();
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        char *token = strtok(input_buffer, DELIM);
        while (token!= NULL) {
            if (current_command.argument_count >= MAX_ARGUMENTS) {
                printf("Too many arguments provided for command.\n");
                break;
            }

            current_command.arguments[current_command.argument_count++] = token;
            token = strtok(NULL, DELIM);
        }

        if (feof(stdin)) {
            break;
        }

        if (current_command.argument_count > 0) {
            execute_command(&current_command);
            current_command.argument_count = 0;
        }
    }

    free(current_command.arguments);
    return 0;
}