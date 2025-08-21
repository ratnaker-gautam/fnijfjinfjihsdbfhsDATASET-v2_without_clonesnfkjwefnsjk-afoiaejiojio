//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 1024

int main() {
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];
    int num_args;

    while (1) {
        printf("$ ");
        fgets(line, MAX_LINE_LENGTH, stdin);

        num_args = parse_args(line, args);

        if (num_args == 0) {
            continue;
        } else if (strcmp(args[0], "exit") == 0) {
            break;
        } else {
            execute_command(args, num_args);
        }
    }

    return 0;
}

int parse_args(char *line, char **args) {
    int num_args = 0;
    char *token = strtok(line, " ");

    while (token != NULL && num_args < MAX_ARGS) {
        args[num_args++] = token;
        token = strtok(NULL, " ");
    }

    return num_args;
}

int execute_command(char **args, int num_args) {
    pid_t pid = fork();

    if (pid == 0) {
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } else if (pid > 0) {
        waitpid(pid, NULL, 0);
    } else {
        perror("fork");
        return 1;
    }

    return 0;
}