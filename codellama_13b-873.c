//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_LINE_LENGTH 100
#define MAX_ARGS 10

typedef struct {
    char *args[MAX_ARGS];
    int argc;
} command_t;

void parse_command(char *line, command_t *cmd) {
    char *token;
    token = strtok(line, " \n");
    int i = 0;
    while (token != NULL) {
        cmd->args[i] = token;
        token = strtok(NULL, " \n");
        i++;
    }
    cmd->argc = i;
}

int execute_command(command_t *cmd) {
    if (cmd->argc == 0) {
        return 0;
    }
    pid_t pid = fork();
    if (pid == 0) {
        execvp(cmd->args[0], cmd->args);
        perror("execvp");
        exit(1);
    } else {
        waitpid(pid, NULL, 0);
    }
    return 0;
}

int main() {
    char line[MAX_LINE_LENGTH];
    command_t cmd;
    while (1) {
        printf("$ ");
        fgets(line, MAX_LINE_LENGTH, stdin);
        parse_command(line, &cmd);
        execute_command(&cmd);
    }
    return 0;
}