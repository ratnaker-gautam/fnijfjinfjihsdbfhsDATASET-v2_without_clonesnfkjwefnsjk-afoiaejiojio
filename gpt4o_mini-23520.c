//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100
#define MAX_NUM_COMMANDS 10

// Function declarations
void execute_command(char **args);
void change_directory(char *path);
void print_working_directory();
void parse_input(char *input, char **commands);
void parse_command(char *command, char **args);
void handle_pipeline(char *input);

int main() {
    char input[MAX_INPUT_SIZE];
    
    while (1) {
        printf("myshell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("fgets failed");
            continue;
        }
        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;

        // Handle the exit command
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Handle piping
        handle_pipeline(input);
    }
    return 0;
}

// Function to handle the inputs with pipes
void handle_pipeline(char *input) {
    char *commands[MAX_NUM_COMMANDS];
    parse_input(input, commands);

    int pipefd[2 * (MAX_NUM_COMMANDS - 1)];
    int i;

    // Creating the pipes
    for (i = 0; i < MAX_NUM_COMMANDS - 1; ++i) {
        if (pipe(pipefd + i * 2) == -1) {
            perror("pipe");
            exit(EXIT_FAILURE);
        }
    }

    // Forking to execute commands
    for (i = 0; commands[i] != NULL; ++i) {
        char *args[MAX_ARG_SIZE];
        parse_command(commands[i], args);

        pid_t pid = fork();
        if (pid == 0) { // Child process
            // If not the last command, output to the next pipe
            if (commands[i + 1] != NULL) {
                dup2(pipefd[i * 2 + 1], STDOUT_FILENO);
            }
            // If not the first command, take input from the previous pipe
            if (i > 0) {
                dup2(pipefd[(i - 1) * 2], STDIN_FILENO);
            }
            // Close all pipe file descriptors in child
            for (int j = 0; j < 2 * (MAX_NUM_COMMANDS - 1); j++) {
                close(pipefd[j]);
            }

            execute_command(args);
            exit(EXIT_FAILURE); // If execute_command fails
        } else if (pid < 0) {
            perror("fork");
            exit(EXIT_FAILURE);
        }
    }

    // Close all the pipes in the parent
    for (int j = 0; j < 2 * (MAX_NUM_COMMANDS - 1); j++) {
        close(pipefd[j]);
    }

    // Wait for all child processes
    for (int j = 0; j < i; j++) {
        wait(NULL);
    }
}

// Function to parse input into separate commands
void parse_input(char *input, char **commands) {
    char *command = strtok(input, "|");
    int i = 0;
    while (command != NULL && i < MAX_NUM_COMMANDS - 1) {
        commands[i++] = command;
        command = strtok(NULL, "|");
    }
    commands[i] = NULL; // Null-terminate the array
}

// Function to parse a command into its arguments
void parse_command(char *command, char **args) {
    char *arg = strtok(command, " ");
    int i = 0;
    while (arg != NULL && i < MAX_ARG_SIZE - 1) {
        args[i++] = arg;
        arg = strtok(NULL, " ");
    }
    args[i] = NULL; // Null-terminate the array
}

// Function to execute a command
void execute_command(char **args) {
    if (args[0] == NULL) {
        return; // No command entered
    }

    // Check for built-in commands
    if (strcmp(args[0], "cd") == 0) {
        change_directory(args[1]);
        return;
    } else if (strcmp(args[0], "pwd") == 0) {
        print_working_directory();
        return;
    }

    // For other commands, fork and execute
    pid_t pid = fork();
    if (pid == 0) { // Child process
        execvp(args[0], args);
        perror("exec failed"); // Only reached if exec fails
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("fork failed");
    } else {
        wait(NULL); // Parent waits for child to finish
    }
}

// Function to change the current directory
void change_directory(char *path) {
    if (path == NULL || chdir(path) != 0) {
        perror("cd error");
    }
}

// Function to print the current working directory
void print_working_directory() {
    char cwd[MAX_INPUT_SIZE];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s\n", cwd);
    } else {
        perror("getcwd error");
    }
}