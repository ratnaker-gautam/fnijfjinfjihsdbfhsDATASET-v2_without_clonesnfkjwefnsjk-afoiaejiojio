//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_ARG 64
#define MAX_ENV 64

typedef struct {
    char *name;
    char *value;
} env_t;

typedef struct {
    char **args;
    int argc;
    int envc;
    env_t *envs;
} command_t;

void split_line(char *line, char ***args) {
    int argc = 0;
    char *token;
    char *saveptr = NULL;

    token = strtok_r(line, " ", &saveptr);
    while (token!= NULL) {
        (*args)[argc++] = strdup(token);
        token = strtok_r(NULL, " ", &saveptr);
    }

    (*args)[argc] = NULL;
}

void execute_command(command_t *cmd) {
    pid_t pid;
    int status;
    int i;

    pid = fork();
    if (pid == 0) {
        for (i = 0; i < cmd->envc; i++) {
            putenv(cmd->envs[i].name);
        }

        execvp(cmd->args[0], cmd->args);
        perror("execvp");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
    }
}

void free_command(command_t *cmd) {
    int i;

    for (i = 0; i < cmd->argc; i++) {
        free(cmd->args[i]);
    }

    free(cmd->args);
    free(cmd->envs);
    free(cmd);
}

int main() {
    char input[MAX_LINE];
    command_t *cmd;
    char **args;
    int i;

    while (fgets(input, MAX_LINE, stdin)!= NULL) {
        cmd = (command_t *)malloc(sizeof(command_t));
        cmd->argc = 0;
        cmd->envc = 0;
        cmd->envs = NULL;

        split_line(input, &args);
        cmd->args = args;

        for (i = 0; i < cmd->argc; i++) {
            if (strncmp(args[i], "export", 6) == 0) {
                cmd->envc++;
                cmd->envs = (env_t *)realloc(cmd->envs, sizeof(env_t) * cmd->envc);
                cmd->envs[cmd->envc - 1].name = strdup(args[i] + 7);
                cmd->envs[cmd->envc - 1].value = strdup(args[i] + 8);
            }
        }

        execute_command(cmd);
        free_command(cmd);
    }

    return 0;
}