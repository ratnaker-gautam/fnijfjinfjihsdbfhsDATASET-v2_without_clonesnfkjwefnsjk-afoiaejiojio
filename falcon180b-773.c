//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define MAX_COMMAND_LENGTH 1024
#define WHITESPACE " \t\r\n"

typedef struct {
    char **args;
    int num_args;
} command_t;

void print_command(command_t *cmd) {
    printf("{");
    for (int i = 0; i < cmd->num_args; i++) {
        printf("%s", cmd->args[i]);
        if (i < cmd->num_args - 1) {
            printf(" ");
        }
    }
    printf("}\n");
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char *token = strtok(input, WHITESPACE);
        command_t cmd;
        cmd.args = malloc(sizeof(char *) * 64);
        cmd.num_args = 0;

        while (token!= NULL) {
            cmd.args[cmd.num_args] = token;
            cmd.num_args++;

            if (cmd.num_args >= 64) {
                printf("Error: Too many arguments.\n");
                for (int i = 0; i < cmd.num_args; i++) {
                    free(cmd.args[i]);
                }
                free(cmd.args);
                cmd.args = NULL;
                cmd.num_args = 0;
                break;
            }

            token = strtok(NULL, WHITESPACE);
        }

        if (cmd.num_args > 0) {
            pid_t pid = fork();

            if (pid == -1) {
                printf("Error: Fork failed.\n");
            } else if (pid == 0) {
                execvp(cmd.args[0], cmd.args);
                printf("Error: %s not found.\n", cmd.args[0]);
                exit(1);
            } else {
                int status;
                waitpid(pid, &status, 0);
            }
        }
    }

    return 0;
}