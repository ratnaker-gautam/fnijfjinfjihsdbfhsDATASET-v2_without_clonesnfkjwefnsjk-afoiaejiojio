//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ARGS 64

void parse_args(char *line, char **args) {
    int i = 0;
    char *token = strtok(line, " ");
    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];
    int status;

    // Main loop
    while (1) {
        // Print the prompt
        printf("$ ");
        fflush(stdout);

        // Get the user's input
        if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
            break;
        }

        // Parse the input into arguments
        parse_args(line, args);

        // Built-in commands
        if (strcmp(args[0], "exit") == 0) {
            break;
        } else if (strcmp(args[0], "cd") == 0) {
            if (chdir(args[1]) == -1) {
                perror("cd");
            }
        } else {
            // Non-built-in commands
            pid_t pid = fork();
            if (pid == 0) {
                // Child process
                execvp(args[0], args);
                perror("execvp");
                exit(1);
            } else {
                // Parent process
                waitpid(pid, &status, 0);
                if (WIFEXITED(status)) {
                    printf("Exit status: %d\n", WEXITSTATUS(status));
                } else {
                    printf("Abnormal termination\n");
                }
            }
        }
    }

    return 0;
}