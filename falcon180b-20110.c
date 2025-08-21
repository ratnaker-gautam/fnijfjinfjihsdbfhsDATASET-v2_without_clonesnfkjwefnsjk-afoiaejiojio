//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

typedef struct {
    char **args;
    int argc;
} command_t;

void execute_command(command_t *command) {
    pid_t pid;
    int status;

    if (command->argc == 0) {
        fprintf(stderr, "No command specified.\n");
        return;
    }

    pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Failed to fork.\n");
        return;
    } else if (pid == 0) {
        if (execvp(command->args[0], command->args) == -1) {
            fprintf(stderr, "Failed to execute '%s'.\n", command->args[0]);
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }
}

command_t *parse_command(char *input) {
    command_t *command = malloc(sizeof(command_t));
    char *token;
    int argc = 0;

    command->args = malloc(sizeof(char *) * MAX_ARGUMENTS);
    command->argc = 0;

    token = strtok(input, DELIM);
    while (token!= NULL) {
        command->args[argc] = strdup(token);
        argc++;

        if (argc >= MAX_ARGUMENTS) {
            fprintf(stderr, "Too many arguments.\n");
            exit(1);
        }

        token = strtok(NULL, DELIM);
    }

    command->argc = argc;
    return command;
}

void print_prompt(void) {
    printf("> ");
}

int main(void) {
    char input[MAX_COMMAND_LENGTH];
    command_t *command;

    print_prompt();
    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        command = parse_command(input);
        execute_command(command);
        free(command->args[0]);
        free(command->args);
        free(command);
        print_prompt();
    }

    return 0;
}