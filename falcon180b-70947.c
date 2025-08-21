//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 512
#define MAX_ARGUMENTS 50
#define DELIM " \t\n\r\a"

typedef struct {
    char **arguments;
    int argument_count;
} command_t;

void initialize_command(command_t *command) {
    command->arguments = NULL;
    command->argument_count = 0;
}

void add_argument(command_t *command, char *argument) {
    command->arguments = realloc(command->arguments, sizeof(char *) * ++command->argument_count);
    command->arguments[command->argument_count - 1] = argument;
}

void free_command(command_t *command) {
    for (int i = 0; i < command->argument_count; i++) {
        free(command->arguments[i]);
    }
    free(command->arguments);
}

command_t *parse_command(char *input) {
    command_t *command = malloc(sizeof(command_t));
    initialize_command(command);

    char *token = strtok(input, DELIM);
    while (token!= NULL) {
        add_argument(command, token);
        token = strtok(NULL, DELIM);
    }

    return command;
}

void execute_command(command_t *command) {
    if (command->argument_count == 0) {
        printf("Invalid command.\n");
        return;
    }

    char *program = command->arguments[0];
    int status;

    pid_t child_pid = fork();
    if (child_pid == -1) {
        printf("Failed to fork process.\n");
        return;
    } else if (child_pid == 0) {
        // Child process
        if (execvp(program, command->arguments) == -1) {
            printf("Failed to execute program.\n");
            exit(1);
        }
    } else {
        // Parent process
        waitpid(child_pid, &status, 0);
    }
}

void loop(void) {
    char input[MAX_COMMAND_LENGTH];
    printf("> ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    command_t *command = parse_command(input);
    execute_command(command);

    free_command(command);
}

int main(void) {
    loop();

    return 0;
}