//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Define the maximum number of arguments that can be passed to a command
#define MAX_ARGS 10

// Define the maximum length of a command
#define MAX_COMMAND_LENGTH 100

// Define the maximum number of commands that can be stored in the history
#define MAX_HISTORY_SIZE 10

// Define the maximum length of a history entry
#define MAX_HISTORY_ENTRY_LENGTH 100

// Define the history file name
#define HISTORY_FILE ".history"

// Define the prompt
#define PROMPT "myshell> "

// Declare the history array
char history[MAX_HISTORY_SIZE][MAX_HISTORY_ENTRY_LENGTH];

// Declare the history index
int history_index = 0;

// Declare the current directory
char cwd[MAX_COMMAND_LENGTH];

// Main function
int main() {
    // Get the current directory
    getcwd(cwd, MAX_COMMAND_LENGTH);

    // Print the prompt
    printf("%s", PROMPT);

    // Loop until the user exits the shell
    while (1) {
        // Read the user input
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        // Parse the command
        char *args[MAX_ARGS];
        int num_args = 0;
        char *token = strtok(command, " ");
        while (token != NULL) {
            args[num_args++] = token;
            token = strtok(NULL, " ");
        }

        // Check if the user entered an empty command
        if (num_args == 0) {
            // Print the prompt
            printf("%s", PROMPT);
            continue;
        }

        // Check if the user entered the "exit" command
        if (strcmp(args[0], "exit") == 0) {
            // Exit the shell
            break;
        }

        // Check if the user entered the "cd" command
        else if (strcmp(args[0], "cd") == 0) {
            // Change the current directory
            if (num_args < 2) {
                // Use the home directory
                chdir(getenv("HOME"));
            } else {
                // Use the specified directory
                chdir(args[1]);
            }

            // Get the new current directory
            getcwd(cwd, MAX_COMMAND_LENGTH);

            // Print the new current directory
            printf("%s\n", cwd);
        }

        // Check if the user entered the "history" command
        else if (strcmp(args[0], "history") == 0) {
            // Print the history
            for (int i = 0; i < history_index; i++) {
                printf("%s\n", history[i]);
            }
        }

        // Otherwise, execute the command
        else {
            // Fork a child process
            pid_t pid = fork();

            // Check if the fork failed
            if (pid < 0) {
                // Print an error message
                perror("fork");
                continue;
            }

            // Child process
            else if (pid == 0) {
                // Execute the command
                execvp(args[0], args);

                // Check if the execvp failed
                perror("execvp");

                // Exit the child process
                exit(EXIT_FAILURE);
            }

            // Parent process
            else {
                // Wait for the child process to finish
                wait(NULL);

                // Add the command to the history
                strcpy(history[history_index++], command);

                // Increment the history index
                history_index = history_index % MAX_HISTORY_SIZE;

                // Print the prompt
                printf("%s", PROMPT);
            }
        }
    }

    // Return 0
    return 0;
}