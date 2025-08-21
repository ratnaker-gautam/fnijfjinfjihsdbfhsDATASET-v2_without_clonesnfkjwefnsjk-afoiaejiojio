//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

typedef struct {
    char **args;
    int argc;
} command_t;

void execute_command(command_t *command) {
    pid_t pid;
    int status;

    if (command->argc == 0) {
        return;
    }

    pid = fork();

    if (pid == -1) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (pid > 0) {
        waitpid(pid, &status, 0);
    } else {
        char *args_copy[command->argc];
        memcpy(args_copy, command->args, sizeof(char *) * command->argc);

        if (execvp(command->args[0], args_copy) == -1) {
            perror("execvp");
            exit(1);
        }
    }
}

command_t *parse_command(char *input) {
    command_t *command = malloc(sizeof(command_t));
    char *token;
    int argc = 0;

    command->args = malloc(sizeof(char *) * MAX_COMMAND_LENGTH);
    command->args[argc++] = strdup(input);

    token = strtok(input, DELIM);

    while (token!= NULL) {
        if (argc >= MAX_COMMAND_LENGTH - 1) {
            fprintf(stderr, "command too long\n");
            exit(1);
        }

        command->args[argc++] = strdup(token);
        token = strtok(NULL, DELIM);
    }

    command->args[argc] = NULL;
    command->argc = argc;

    return command;
}

int main(int argc, char **argv) {
    char input[MAX_COMMAND_LENGTH];
    command_t *command;

    printf("Unix-like Shell\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "exit\n") == 0) {
            break;
        }

        command = parse_command(input);
        execute_command(command);
        free(command->args[0]);
        free(command->args);
        free(command);
    }

    return 0;
}