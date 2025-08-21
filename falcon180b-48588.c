//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Alan Turing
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

void initialize_command(command_t *command) {
    command->arguments = NULL;
    command->argument_count = 0;
}

void free_command(command_t *command) {
    for (int i = 0; i < command->argument_count; i++) {
        free(command->arguments[i]);
    }
    free(command->arguments);
}

void execute_command(command_t *command) {
    if (command->argument_count == 0) {
        printf("No arguments provided for command.\n");
        return;
    }

    char *program = command->arguments[0];
    pid_t pid = fork();

    if (pid == 0) {
        // Child process
        for (int i = 1; i < command->argument_count; i++) {
            char *argument = command->arguments[i];
            if (argument!= NULL) {
                execlp(program, program, argument, NULL);
            }
        }
        execlp(program, program, NULL);
        exit(1);
    } else if (pid < 0) {
        printf("Failed to fork process.\n");
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

command_t *parse_input(char *input) {
    command_t *command = malloc(sizeof(command_t));
    initialize_command(command);

    char *token = strtok(input, DELIM);
    while (token!= NULL) {
        command->arguments = realloc(command->arguments, sizeof(char *) * ++command->argument_count);
        command->arguments[command->argument_count - 1] = strdup(token);
        token = strtok(NULL, DELIM);
    }

    return command;
}

void loop(void) {
    char input[MAX_COMMAND_LENGTH];
    printf("> ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    command_t *command = parse_input(input);
    execute_command(command);
    free_command(command);
}

int main(void) {
    loop();
    return 0;
}