//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <string.h>

// Macros
#define MAX_ARGS 10
#define MAX_LINE_LENGTH 1024
#define NORMAL_MODE 0
#define BACKGROUND_MODE 1

// Function prototypes
void parse_args(char *line, char **args, int *background);
void execute(char **args, int background);

// Main function
int main() {
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];
    int background;

    // Run the shell indefinitely
    while (1) {
        // Print the prompt
        printf("mysh> ");

        // Read a line from the user
        fgets(line, MAX_LINE_LENGTH, stdin);

        // Parse the arguments from the line
        parse_args(line, args, &background);

        // Execute the command
        execute(args, background);
    }

    return 0;
}

// Function to parse the arguments from a line
void parse_args(char *line, char **args, int *background) {
    char *token;
    int i = 0;

    // Get the first token (the command)
    token = strtok(line, " ");
    args[i++] = token;

    // Get the rest of the tokens (the arguments)
    while ((token = strtok(NULL, " ")) != NULL) {
        args[i++] = token;
    }

    // Check if the last argument is "&" (indicating background mode)
    if (strcmp(args[i-1], "&") == 0) {
        *background = 1;
        args[i-1] = NULL;
    } else {
        *background = 0;
    }
}

// Function to execute a command
void execute(char **args, int background) {
    pid_t pid;

    // Fork a child process
    pid = fork();

    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Error");
            exit(1);
        }
    } else {
        // Parent process
        if (!background) {
            // Wait for the child process to finish
            waitpid(pid, NULL, 0);
        }
    }
}