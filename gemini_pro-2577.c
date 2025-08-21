//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 100

int main() {
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];
    int num_args;

    while (1) {
        printf("> ");
        fflush(stdout);

        if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
            break;
        }

        num_args = 0;
        char *token = strtok(line, " ");
        while (token != NULL) {
            args[num_args] = token;
            num_args++;
        }

        if (num_args == 0) {
            continue;
        }

        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        pid_t pid = fork();
        if (pid == 0) {
            execvp(args[0], args);
            perror("execvp");
            exit(1);
        } else if (pid < 0) {
            perror("fork");
        } else {
            waitpid(pid, NULL, 0);
        }
    }

    return 0;
}