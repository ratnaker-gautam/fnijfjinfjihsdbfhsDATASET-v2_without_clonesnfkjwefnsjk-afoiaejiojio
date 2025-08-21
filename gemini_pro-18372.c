//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Define the shell's maximum command line length
#define MAX_LINE_LENGTH 1024

// Define the shell's maximum number of arguments
#define MAX_ARGS 32

// Define the shell's history size
#define HISTORY_SIZE 10

// Define the shell's prompt
#define PROMPT "myshell> "

// Define the shell's built-in commands
#define BUILTIN_COMMANDS \
    "cd", "exit", "help", "history"

// Define the shell's built-in command functions
int builtin_cd(char **args);
int builtin_exit(char **args);
int builtin_help(char **args);
int builtin_history(char **args);

// Define the shell's history array
char *history[HISTORY_SIZE];

// Define the shell's current history position
int history_position = 0;

// Main function
int main() {
    // Initialize the shell's history
    for (int i = 0; i < HISTORY_SIZE; i++) {
        history[i] = NULL;
    }

    // Main loop
    while (1) {
        // Print the shell's prompt
        printf(PROMPT);

        // Read the shell's command line
        char line[MAX_LINE_LENGTH];
        fgets(line, MAX_LINE_LENGTH, stdin);

        // Parse the shell's command line
        char *args[MAX_ARGS];
        int num_args = 0;
        char *token = strtok(line, " ");
        while (token != NULL) {
            args[num_args++] = token;
            token = strtok(NULL, " ");
        }

        // Handle the shell's built-in commands
        if (num_args > 0) {
            if (strcmp(args[0], "cd") == 0) {
                builtin_cd(args);
            } else if (strcmp(args[0], "exit") == 0) {
                builtin_exit(args);
            } else if (strcmp(args[0], "help") == 0) {
                builtin_help(args);
            } else if (strcmp(args[0], "history") == 0) {
                builtin_history(args);
            } else {
                // Fork a child process to execute the command
                pid_t pid = fork();
                if (pid == 0) {
                    // Child process
                    execvp(args[0], args);
                    perror("execvp");
                    exit(1);
                } else {
                    // Parent process
                    int status;
                    waitpid(pid, &status, 0);
                }
            }
        }

        // Add the command to the shell's history
        if (num_args > 0) {
            history[history_position++] = strdup(line);
            if (history_position >= HISTORY_SIZE) {
                history_position = 0;
            }
        }
    }

    return 0;
}

// Built-in command functions

int builtin_cd(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "cd: no argument\n");
        return 1;
    }

    if (chdir(args[1]) != 0) {
        perror("cd");
        return 1;
    }

    return 0;
}

int builtin_exit(char **args) {
    exit(0);
}

int builtin_help(char **args) {
    printf("Built-in commands:\n");
    printf("  cd\n");
    printf("  exit\n");
    printf("  help\n");
    printf("  history\n");
    return 0;
}

int builtin_history(char **args) {
    for (int i = 0; i < HISTORY_SIZE; i++) {
        if (history[i] != NULL) {
            printf("%s", history[i]);
        }
    }
    return 0;
}