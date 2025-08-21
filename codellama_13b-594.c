//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARGS 16

int main(void) {
    char *args[MAX_ARGS];
    char cmd[MAX_CMD_LENGTH];
    int argc;
    pid_t pid;
    int status;

    while (1) {
        printf("$ ");
        fgets(cmd, MAX_CMD_LENGTH, stdin);
        cmd[strcspn(cmd, "\n")] = '\0';

        argc = parse_cmd(cmd, args);
        if (argc == 0) {
            continue;
        }

        pid = fork();
        if (pid < 0) {
            perror("fork");
            exit(1);
        } else if (pid == 0) {
            execvp(args[0], args);
            perror("execvp");
            exit(1);
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}

int parse_cmd(char *cmd, char *args[]) {
    char *token;
    int i = 0;

    token = strtok(cmd, " ");
    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }

    args[i] = NULL;
    return i;
}