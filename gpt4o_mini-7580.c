//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100

// Function to display the prompt.
void display_prompt() {
    printf("my_shell> ");
    fflush(stdout); // Ensure prompt is printed immediately.
}

// Function to parse the input command.
void parse_input(char *input, char **args) {
    int i = 0;
    char *token = strtok(input, " \n");

    while (token != NULL) {
        args[i++] = token; // Store token in args array.
        token = strtok(NULL, " \n");
    }
    args[i] = NULL; // Null-terminate the args array.
}

// Function to execute the command using fork and exec.
void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork(); // Create a new process.

    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // This is the child process.
        if (execvp(args[0], args) == -1) {
            perror("exec");
        }
        exit(EXIT_FAILURE); // Exit child process if exec fails.
    } else {
        // This is the parent process.
        do {
            wpid = waitpid(pid, &status, WUNTRACED); // Wait for child to finish.
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

// Main shell loop function.
void shell_loop() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARG_SIZE];

    while (1) {
        display_prompt(); // Display prompt to user.

        if (fgets(input, sizeof(input), stdin) == NULL) {
            if (feof(stdin)) {
                // Handle end-of-file (Ctrl+D).
                printf("\nExiting shell.\n");
                break;
            } else {
                perror("fgets");
                continue; // Just continue on errors.
            }
        }

        // Check for empty input.
        if (input[0] == '\n') {
            continue; // Skip empty input.
        }

        parse_input(input, args); // Parse command input.
        
        // Check for built-in commands.
        if (strcmp(args[0], "exit") == 0) {
            printf("Exiting shell.\n");
            break; // Exit the shell loop.
        } else if (strcmp(args[0], "cd") == 0) {
            if (args[1] == NULL) {
                fprintf(stderr, "cd: missing argument\n");
            } else {
                if (chdir(args[1]) != 0) {
                    perror("cd");
                }
            }
            continue; // Skip execution for built-in commands.
        } else if (strcmp(args[0], "help") == 0) {
            printf("Basic commands:\n");
            printf("1. cd <directory> - Change the current directory.\n");
            printf("2. exit - Exit the shell.\n");
            printf("3. help - Display this help message.\n");
            continue; // Skip execution for help.
        }

        execute_command(args); // Execute the command.
    }
}

// Main function.
int main() {
    shell_loop(); // Start the shell.
    return EXIT_SUCCESS; // Normal exit.
}