//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 50
#define DELIM " \t\r\n\a"

typedef struct {
    char **arguments;
    int argument_count;
} command_t;

void split_command(char *command, command_t *cmd) {
    char *token = strtok(command, DELIM);
    cmd->arguments = malloc(MAX_ARGUMENTS * sizeof(char *));
    cmd->argument_count = 0;

    while (token!= NULL && cmd->argument_count < MAX_ARGUMENTS) {
        cmd->arguments[cmd->argument_count] = strdup(token);
        cmd->argument_count++;
        token = strtok(NULL, DELIM);
    }
}

int execute_command(command_t *cmd) {
    pid_t pid;
    int status;

    if (cmd->argument_count == 0) {
        fprintf(stderr, "Error: No command specified.\n");
        return 1;
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        if (execvp(cmd->arguments[0], cmd->arguments) == -1) {
            perror("execvp");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }

    return 0;
}

void loop(void) {
    char input[MAX_COMMAND_LENGTH];
    command_t cmd;

    printf("> ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    split_command(input, &cmd);
    execute_command(&cmd);
}

int main(void) {
    loop();

    return 0;
}