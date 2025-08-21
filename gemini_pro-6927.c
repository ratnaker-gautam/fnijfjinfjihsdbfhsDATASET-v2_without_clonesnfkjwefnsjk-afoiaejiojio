//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 1024

int main() {
    // Declare variables
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];
    int numArgs;
    pid_t pid;
    int status;

    // Main loop
    while (1) {
        // Print prompt
        printf("$ ");

        // Get input line
        fgets(line, MAX_LINE_LENGTH, stdin);

        // Parse input line into arguments
        numArgs = parseArgs(line, args);

        // Check for special commands
        if (strcmp(args[0], "exit") == 0) {
            exit(0);
        }

        // Fork a new process
        pid = fork();

        // Child process
        if (pid == 0) {
            // Execute command
            execvp(args[0], args);

            // If execvp fails, print error and exit
            perror("execvp");
            exit(1);
        }

        // Parent process
        else {
            // Wait for child process to finish
            waitpid(pid, &status, 0);

            // Check child process exit status
            if (WIFEXITED(status)) {
                printf("Child process exited with status %d\n", WEXITSTATUS(status));
            }
            else {
                printf("Child process terminated abnormally\n");
            }
        }
    }

    return 0;
}

// Parse input line into arguments
int parseArgs(char *line, char *args[]) {
    int numArgs = 0;
    int i = 0;

    // Tokenize line by whitespace
    char *token = strtok(line, " \n");

    // While there are tokens
    while (token != NULL) {
        // Store token as argument
        args[i] = token;

        // Increment number of arguments
        numArgs++;

        // Get next token
        token = strtok(NULL, " \n");
    }

    // Add NULL terminator to argument list
    args[numArgs] = NULL;

    return numArgs;
}