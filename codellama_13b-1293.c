//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ARGS 10
#define MAX_CMD_LEN 256

struct command {
    char cmd[MAX_CMD_LEN];
    char args[MAX_ARGS][MAX_CMD_LEN];
    int num_args;
};

void execute_command(struct command *cmd) {
    if (strcmp(cmd->cmd, "exit") == 0) {
        exit(0);
    } else if (strcmp(cmd->cmd, "cd") == 0) {
        if (cmd->num_args == 1) {
            chdir(cmd->args[0]);
        } else {
            fprintf(stderr, "cd: too many arguments\n");
        }
    } else {
        fprintf(stderr, "command not found: %s\n", cmd->cmd);
    }
}

void parse_command(char *line, struct command *cmd) {
    char *token;
    int i = 0;

    token = strtok(line, " ");
    while (token != NULL) {
        strcpy(cmd->args[i], token);
        i++;
        token = strtok(NULL, " ");
    }

    cmd->num_args = i;
    strcpy(cmd->cmd, cmd->args[0]);
}

int main() {
    struct command cmd;
    char line[MAX_CMD_LEN];

    while (1) {
        printf("> ");
        fgets(line, MAX_CMD_LEN, stdin);
        parse_command(line, &cmd);
        execute_command(&cmd);
    }

    return 0;
}