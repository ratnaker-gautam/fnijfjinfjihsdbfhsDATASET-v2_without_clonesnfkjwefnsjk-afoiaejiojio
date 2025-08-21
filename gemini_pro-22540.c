//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 100

int main() {
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];
    int num_args;
    pid_t pid;
    int status;

    while (1) {
        printf("Enter a command: ");
        fgets(line, MAX_LINE_LENGTH, stdin);

        // Parse the command line into arguments
        num_args = 0;
        char *token = strtok(line, " ");
        while (token != NULL && num_args < MAX_ARGS) {
            args[num_args++] = token;
            token = strtok(NULL, " ");
        }

        // Check if the command is empty
        if (num_args == 0) {
            continue;
        }

        // Check if the command is "exit"
        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        // Fork a child process
        pid = fork();
        if (pid == -1) {
            perror("fork");
            exit(1);
        }

        // Child process
        if (pid == 0) {
            // Execute the command
            execvp(args[0], args);

            // If execvp fails, print an error message and exit
            perror("execvp");
            exit(1);
        }

        // Parent process
        else {
            // Wait for the child process to finish
            waitpid(pid, &status, 0);

            // Print the exit status of the child process
            printf("Child process exited with status %d\n", status);
        }
    }

    return 0;
}