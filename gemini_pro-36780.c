//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 64
#define MAX_LINE_LENGTH 1024

int main() {
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];
    int argc;
    int status;
    pid_t pid;

    while (1) {
        printf("$ ");
        fflush(stdout);

        if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
            break;
        }

        // Parse the line into arguments.
        argc = 0;
        char *token = strtok(line, " ");
        while (token != NULL && argc < MAX_ARGS) {
            args[argc++] = token;
            token = strtok(NULL, " ");
        }
        args[argc] = NULL;

        // If there are no arguments, continue to the next line.
        if (argc == 0) {
            continue;
        }

        // Fork a child process to execute the command.
        pid = fork();
        if (pid < 0) {
            perror("fork");
            exit(1);
        } else if (pid == 0) {
            // Child process.
            execvp(args[0], args);
            perror("execvp");
            exit(1);
        } else {
            // Parent process.
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}