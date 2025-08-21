//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 16

int main() {
    char cmd[MAX_CMD_LEN];
    char *args[MAX_ARGS];
    int num_args;

    while (1) {
        printf("$ ");
        fgets(cmd, MAX_CMD_LEN, stdin);

        num_args = parse_command(cmd, args);

        if (num_args == 0) {
            continue;
        }

        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        if (strcmp(args[0], "cd") == 0) {
            change_directory(args[1]);
        } else {
            execute_command(args);
        }
    }

    return 0;
}

int parse_command(char *cmd, char **args) {
    int i;

    for (i = 0; i < MAX_ARGS; i++) {
        args[i] = strsep(&cmd, " ");

        if (args[i] == NULL) {
            break;
        }
    }

    return i;
}

void change_directory(char *path) {
    if (chdir(path) != 0) {
        perror("Error changing directory");
    }
}

void execute_command(char **args) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid < 0) {
        perror("Error forking");
    } else if (pid == 0) {
        execvp(args[0], args);
        perror("Error executing command");
        exit(1);
    } else {
        wait(&status);
    }
}