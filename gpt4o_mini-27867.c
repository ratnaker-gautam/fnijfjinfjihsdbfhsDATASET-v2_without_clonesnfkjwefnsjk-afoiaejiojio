//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARGS 100

void clear_buff(char *buffer) {
    for (int i = 0; i < MAX_INPUT_SIZE; ++i) {
        buffer[i] = 0;
    }
}

void parse_input(char *input, char **args) {
    char *token = strtok(input, " \n");
    int index = 0;
    while (token != NULL) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL; // NULL-terminate the arguments array
}

void execute_command(char **args) {
    pid_t pid = fork();
    
    if (pid == -1) {
        perror("Failed to create process");
        exit(EXIT_FAILURE);
    }
    
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Command execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        wait(NULL); // Wait for child process to finish
    }
}

void display_prompt() {
    char cwd[MAX_INPUT_SIZE];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("\033[1;32m%s\033[0m$ ", cwd); // Green colored prompt
    } else {
        perror("getcwd() error");
    }
}

void handle_exit() {
    printf("Exiting the shell. Goodbye!\n");
    exit(0);
}

int main() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARGS];

    while (1) {
        display_prompt();
        
        // Clear the input buffer
        clear_buff(input);

        // Read input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue; // Prompt again
        }

        // Ignore empty input
        if (strcmp(input, "\n") == 0) {
            continue;
        }

        // Check for exit command
        if (strncmp(input, "exit", 4) == 0) {
            handle_exit();
        }

        // Parse input into arguments
        parse_input(input, args);
        
        // Check for built-in commands
        if (strcmp(args[0], "cd") == 0) {
            if (args[1] == NULL) {
                fprintf(stderr, "cd: missing argument\n");
            } else if (chdir(args[1]) != 0) {
                perror("cd failed");
            }
            continue; // Skip execution of external command
        }

        // Execute command
        execute_command(args);
    }

    return 0;
}