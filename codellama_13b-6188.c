//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: decentralized
// Decentralized Unix-like shell program

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024

int main(int argc, char *argv[]) {
    char cmd[MAX_CMD_LEN];
    char *cmd_args[MAX_CMD_LEN];
    int cmd_args_len;
    pid_t pid;
    int status;

    while (1) {
        printf("$ ");
        fgets(cmd, MAX_CMD_LEN, stdin);
        cmd_args_len = parse_command(cmd, cmd_args);

        if (cmd_args_len == 0) {
            continue;
        }

        pid = fork();

        if (pid == 0) {
            // Child process
            if (execvp(cmd_args[0], cmd_args) == -1) {
                printf("Command not found: %s\n", cmd_args[0]);
                exit(1);
            }
        } else {
            // Parent process
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}

int parse_command(char *cmd, char *cmd_args[]) {
    int cmd_args_len = 0;
    char *token;
    char *delim = " ";

    token = strtok(cmd, delim);

    while (token != NULL) {
        cmd_args[cmd_args_len] = token;
        cmd_args_len++;
        token = strtok(NULL, delim);
    }

    return cmd_args_len;
}