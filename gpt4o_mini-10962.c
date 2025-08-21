//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Buffer size for command input
#define CMD_BUFFER_SIZE 1024
// Maximum number of arguments for a command
#define MAX_ARGS 100

// Function to parse the input command into arguments
void parse_command(char* command, char** args) {
    int position = 0;
    char* token = strtok(command, " \n");
    
    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, " \n");
    }
    args[position] = NULL;  // Terminate the argument list
}

// Function to execute built-in commands
int execute_builtin(char** args) {
    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "cd: missing argument\n");
        } else {
            if (chdir(args[1]) != 0) {
                perror("cd failed");
            }
        }
        return 1;  // Indicate that a built-in command was executed
    }
    return 0;  // Indicate that it was not a built-in command
}

// Function to execute the command using fork and exec
void execute_command(char** args) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Command execution failed");
        }
        exit(1);  // Exit child process if execution fails
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);  // Wait for child process to finish
    }
}

// Main loop to read commands and process them
void shell_loop() {
    char* command = NULL;
    char* args[MAX_ARGS];
    size_t buffer_size = 0;

    while (1) {
        printf("myshell> ");
        ssize_t line_size = getline(&command, &buffer_size, stdin);
        if (line_size == -1) {
            perror("getline failed");
            exit(1);
        }

        parse_command(command, args);

        if (args[0] == NULL) {
            // Empty command
            continue;
        }

        // Check for built-in commands first
        if (execute_builtin(args)) {
            continue;
        }

        // Execute any other commands
        execute_command(args);
    }

    free(command);  // Free the command buffer
}

// Program entry point
int main() {
    // Print a welcome message with a hint
    printf("Welcome to My Shell! Type 'exit' to quit or 'cd <dir>' to change directories.\n");
    
    // Start the shell loop
    shell_loop();

    return 0;
}