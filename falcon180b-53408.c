//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

typedef struct {
    char *args[MAX_ARGUMENTS];
    int num_args;
} command_t;

void split_command(char *command, command_t *cmd) {
    char *token = strtok(command, DELIM);
    int i = 0;

    while (token!= NULL && i < MAX_ARGUMENTS) {
        cmd->args[i] = token;
        i++;
        token = strtok(NULL, DELIM);
    }

    cmd->num_args = i;
}

int main(int argc, char *argv[]) {
    char input[MAX_COMMAND_LENGTH];
    command_t cmd;

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        split_command(input, &cmd);

        if (strcmp(cmd.args[0], "exit") == 0) {
            break;
        } else if (strcmp(cmd.args[0], "cd") == 0) {
            if (cmd.num_args!= 2) {
                printf("Usage: cd [directory]\n");
            } else {
                if (chdir(cmd.args[1])!= 0) {
                    perror("chdir");
                }
            }
        } else {
            pid_t pid = fork();

            if (pid == -1) {
                perror("fork");
            } else if (pid == 0) {
                if (execvp(cmd.args[0], cmd.args) == -1) {
                    perror("execvp");
                }
            }
        }
    }

    return 0;
}