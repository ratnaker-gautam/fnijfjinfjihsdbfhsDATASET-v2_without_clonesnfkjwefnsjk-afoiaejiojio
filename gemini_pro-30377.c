//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LINE 1024

int main(int argc, char *argv[])
{
    char line[MAX_LINE];
    char *args[MAX_LINE/2 + 1]; // +1 for the NULL terminator
    int num_args;

    while (1) {
        // Prompt the user for input
        printf("> ");
        fflush(stdout);

        // Read the user's input
        if (fgets(line, MAX_LINE, stdin) == NULL) {
            break;
        }

        // Parse the user's input into arguments
        num_args = 0;
        char *token = strtok(line, " ");
        while (token != NULL) {
            args[num_args++] = token;
            token = strtok(NULL, " ");
        }
        args[num_args] = NULL; // Null-terminate the array of arguments

        // Execute the command
        if (num_args == 0) {
            // No command entered, so do nothing
        } else if (strcmp(args[0], "exit") == 0) {
            // Exit the shell
            break;
        } else {
            // Execute the command
            pid_t pid = fork();
            if (pid == 0) {
                // Child process
                execvp(args[0], args);
                perror("execvp");
                exit(1);
            } else if (pid > 0) {
                // Parent process
                waitpid(pid, NULL, 0);
            } else {
                // Fork failed
                perror("fork");
            }
        }
    }

    return 0;
}