//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 100

void execute_command(char **args);
void parse_command(char *command, char **args);
void handle_redirection(char **args, int *input_fd, int *output_fd);
int is_background_process(char **args);

int main() {
    char command[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGS];
    int should_run = 1;

    while (should_run) {
        printf("> "); // Display shell prompt
        if (fgets(command, MAX_COMMAND_LENGTH, stdin) == NULL) {
            perror("fgets failed");
            continue;
        }

        // Remove trailing newline character
        command[strcspn(command, "\n")] = 0;

        parse_command(command, args);

        if (args[0] == NULL) {
            continue; // Empty command
        }

        // Check for "exit" command to terminate the shell
        if (strcmp(args[0], "exit") == 0) {
            should_run = 0;
            continue;
        }

        int input_fd = 0;  // Default: stdin
        int output_fd = 1; // Default: stdout
        handle_redirection(args, &input_fd, &output_fd);

        if (fork() == 0) { // Create child process
            if (input_fd != 0) {
                dup2(input_fd, STDIN_FILENO); // Redirect input
                close(input_fd);
            }
            if (output_fd != 1) {
                dup2(output_fd, STDOUT_FILENO); // Redirect output
                close(output_fd);
            }
            execute_command(args);
            exit(EXIT_FAILURE); // Exit child process if command fails
        } else {
            if (!is_background_process(args)) {
                wait(NULL); // Wait for child to finish if not background
            }
        }
    }

    return 0;
}

void execute_command(char **args) {
    if (execvp(args[0], args) == -1) {
        perror("execvp failed");
        exit(EXIT_FAILURE);
    }
}

void parse_command(char *command, char **args) {
    char *token = strtok(command, " ");
    int position = 0;

    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, " ");
    }
    args[position] = NULL; // Null-terminate the array
}

void handle_redirection(char **args, int *input_fd, int *output_fd) {
    for (int i = 0; args[i] != NULL; i++) {
        if (strcmp(args[i], "<") == 0) {
            // Input redirection
            if (args[i + 1] == NULL) {
                fprintf(stderr, "No input file specified\n");
                exit(EXIT_FAILURE);
            }
            *input_fd = open(args[i + 1], O_RDONLY);
            if (*input_fd < 0) {
                perror("Input redirection failed");
                exit(EXIT_FAILURE);
            }
            args[i] = NULL; // Remove redirection operator
        } else if (strcmp(args[i], ">") == 0) {
            // Output redirection
            if (args[i + 1] == NULL) {
                fprintf(stderr, "No output file specified\n");
                exit(EXIT_FAILURE);
            }
            *output_fd = open(args[i + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (*output_fd < 0) {
                perror("Output redirection failed");
                exit(EXIT_FAILURE);
            }
            args[i] = NULL; // Remove redirection operator
        }
    }
}

int is_background_process(char **args) {
    int position = 0;
    while (args[position] != NULL) {
        position++;
    }
    if (position > 0 && strcmp(args[position - 1], "&") == 0) {
        args[position - 1] = NULL; // Remove '&' from arguments
        return 1; // Indicate background process
    }
    return 0; // Not a background process
}