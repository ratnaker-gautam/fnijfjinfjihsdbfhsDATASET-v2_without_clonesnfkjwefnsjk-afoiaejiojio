//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <fcntl.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 1024

int main() {
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];
    int num_args;
    int status;
    int fd[2];

    while (1) {
        // Print the prompt
        printf("minishell$ ");

        // Read the user's input
        fgets(line, MAX_LINE_LENGTH, stdin);

        // Parse the user's input into arguments
        num_args = parse_args(line, args);

        // Check if the user entered a blank line
        if (num_args == 0) {
            continue;
        }

        // Check if the user entered the exit command
        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        // Create a pipe
        if (pipe(fd) == -1) {
            perror("pipe");
            exit(1);
        }

        // Fork a child process
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            exit(1);
        }

        // Child process
        if (pid == 0) {
            // Close the read end of the pipe
            close(fd[0]);

            // Redirect stdout to the write end of the pipe
            dup2(fd[1], 1);

            // Execute the command
            execvp(args[0], args);

            // If execvp returns, it means the command was not found
            perror("execvp");
            exit(1);
        }

        // Parent process
        else {
            // Close the write end of the pipe
            close(fd[1]);

            // Wait for the child process to finish
            waitpid(pid, &status, 0);

            // Read the output from the child process
            char output[MAX_LINE_LENGTH];
            int num_bytes_read = read(fd[0], output, MAX_LINE_LENGTH);

            // Print the output to the screen
            printf("%s", output);
        }
    }

    return 0;
}

int parse_args(char *line, char *args[]) {
    int num_args = 0;

    // Tokenize the line into arguments
    char *token = strtok(line, " ");
    while (token != NULL) {
        args[num_args] = token;
        num_args++;

        // Get the next token
        token = strtok(NULL, " ");
    }

    // Add a NULL terminator to the end of the list of arguments
    args[num_args] = NULL;

    return num_args;
}