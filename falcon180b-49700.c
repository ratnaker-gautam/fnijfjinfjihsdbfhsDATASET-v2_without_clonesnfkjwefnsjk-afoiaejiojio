//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

typedef struct {
    char **args;
    int   argc;
} command_t;

void execute_command(command_t *cmd) {
    pid_t pid;
    int status;

    if (cmd->argc == 0) {
        fprintf(stderr, "No command specified.\n");
        return;
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        if (execvp(cmd->args[0], cmd->args) == -1) {
            perror("execvp");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }
}

void print_prompt(void) {
    printf("> ");
}

command_t *parse_input(char *input) {
    command_t *cmd = malloc(sizeof(command_t));
    char *token;
    int argc = 0;

    cmd->args = malloc(MAX_COMMAND_LENGTH * sizeof(char *));
    cmd->args[argc++] = strdup("");

    token = strtok(input, DELIM);
    while (token!= NULL) {
        cmd->args[argc++] = strdup(token);
        token = strtok(NULL, DELIM);
    }
    cmd->args[argc] = NULL;
    cmd->argc = argc;

    return cmd;
}

int main(void) {
    char input[MAX_COMMAND_LENGTH];
    command_t *cmd;

    print_prompt();

    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        cmd = parse_input(input);
        execute_command(cmd);
        free(cmd->args[0]);
        for (int i = 1; i < cmd->argc; i++) {
            free(cmd->args[i]);
        }
        free(cmd->args);
        free(cmd);
        print_prompt();
    }

    return 0;
}