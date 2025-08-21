//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: relaxed
/*
 * C Basic Unix-like Shell
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_SIZE 256
#define MAX_ARGS 16

int main(int argc, char *argv[]) {
    char cmd[MAX_CMD_SIZE];
    char *args[MAX_ARGS];
    int args_count;
    int pid;
    int status;

    while (1) {
        printf("$ ");
        fgets(cmd, MAX_CMD_SIZE, stdin);
        cmd[strcspn(cmd, "\n")] = 0;

        args_count = parse_cmd(cmd, args);
        if (args_count == 0) {
            continue;
        }

        pid = fork();
        if (pid == 0) {
            // Child process
            execvp(args[0], args);
            perror("execvp");
            exit(1);
        } else if (pid > 0) {
            // Parent process
            waitpid(pid, &status, 0);
        } else {
            perror("fork");
        }
    }

    return 0;
}

int parse_cmd(char *cmd, char *args[]) {
    int i;
    char *token;

    token = strtok(cmd, " ");
    i = 0;
    while (token != NULL && i < MAX_ARGS) {
        args[i] = token;
        token = strtok(NULL, " ");
        i++;
    }

    return i;
}