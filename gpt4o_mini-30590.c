//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT 1024 // Maximum input size
#define MAX_ARGS 100   // Maximum arguments count
#define DELIM " \n"    // Token delimiter

void execute_command(char **args);
void change_directory(char *path);
void handle_signal(int signo);
void print_prompt();

int main() {
    char input[MAX_INPUT]; // User input
    char *args[MAX_ARGS];  // Arguments for the command
    pid_t pid;             // Process ID

    // Signal handling for child processes
    signal(SIGINT, handle_signal);
    
    while (1) {
        print_prompt(); // Display prompt
        if (fgets(input, sizeof(input), stdin) == NULL) {
            // Handle EOF or error
            printf("\nExiting shell.\n");
            break;
        }

        // Tokenize the input
        int i = 0;
        args[i] = strtok(input, DELIM);
        while (args[i] != NULL && i < MAX_ARGS - 1) {
            i++;
            args[i] = strtok(NULL, DELIM);
        }
        args[i] = NULL; // Null terminate the args array

        // Exit shell if user types "exit"
        if (args[0] == NULL) {
            continue; // Empty input, ignore
        } else if (strcmp(args[0], "exit") == 0) {
            break;
        }

        // Handle built-in commands
        if (strcmp(args[0], "cd") == 0) {
            if (args[1] == NULL) {
                fprintf(stderr, "cd: missing argument\n");
            } else {
                change_directory(args[1]);
            }
            continue;
        }

        // Fork a child process to run the command
        pid = fork();
        if (pid < 0) {
            fprintf(stderr, "Fork failed\n");
            exit(1);
        } else if (pid == 0) {
            // Child process
            execute_command(args);
            exit(0); // Exit child process
        } else {
            // Parent process
            wait(NULL); // Wait for the child to finish
        }
    }
    return 0;
}

// Function to execute command
void execute_command(char **args) {
    if (execvp(args[0], args) == -1) {
        perror("Error executing command");
    }
}

// Function to change directory
void change_directory(char *path) {
    if (chdir(path) != 0) {
        perror("cd failed");
    }
}

// Function to handle signals
void handle_signal(int signo) {
    // Handle interrupt signal (Ctrl+C)
    if (signo == SIGINT) {
        printf("\nUse 'exit' to quit the shell.\n");
    }
}

// Function to print shell prompt
void print_prompt() {
    char cwd[MAX_INPUT];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s$ ", cwd);
    } else {
        perror("getcwd() error");
    }
}