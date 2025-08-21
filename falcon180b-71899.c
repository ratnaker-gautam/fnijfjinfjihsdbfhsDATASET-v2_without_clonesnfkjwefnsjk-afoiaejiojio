//Falcon-180B DATASET v1.0 Category: System administration ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 10
#define DEFAULT_SHELL "/bin/bash"

typedef struct {
    char **args;
    int num_args;
    char input[MAX_COMMAND_LENGTH];
} command_t;

int main() {
    pid_t pid;
    int status;
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    command_t cmd;

    cmd.num_args = 0;
    cmd.args = malloc(MAX_ARGS * sizeof(char*));

    while (1) {
        printf("> ");
        read = getline(&line, &len, stdin);
        if (read == -1) {
            free(line);
            exit(1);
        }

        strcpy(cmd.input, line);
        tokenize(cmd.input, &cmd.num_args, cmd.args);

        if (cmd.num_args == 0) {
            continue;
        }

        pid = fork();
        if (pid == -1) {
            printf("Error: fork failed.\n");
            exit(1);
        } else if (pid == 0) {
            execvp(cmd.args[0], cmd.args);
            exit(1);
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}

void tokenize(char *str, int *num_tokens, char **tokens) {
    char *token;
    int i = 0;

    token = strtok(str, " ");
    while (token!= NULL) {
        tokens[i] = token;
        i++;
        if (i >= MAX_ARGS) {
            break;
        }
        token = strtok(NULL, " ");
    }

    *num_tokens = i;
}