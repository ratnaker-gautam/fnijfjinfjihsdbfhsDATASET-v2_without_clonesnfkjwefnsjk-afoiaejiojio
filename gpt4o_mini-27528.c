//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_NUM_ARGUMENTS 100

// Function to display the prompt
void display_prompt() {
    printf("CustomShell> ");
}

// Function to parse user input into arguments
int parse_input(char* input, char** args) {
    int idx = 0;
    char* token = strtok(input, " \n");
    
    while (token != NULL) {
        args[idx++] = token;
        token = strtok(NULL, " \n");
    }
    args[idx] = NULL; // Null-terminate the array
    return idx; // Return the number of arguments
}

// Function to execute a command
void execute_command(char** args) {
    pid_t pid, wpid;
    int status;

    if ((pid = fork()) == -1) {
        perror("fork");
        return;
    }

    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("exec");
        }
        exit(EXIT_FAILURE);
    } else { // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

// Function to handle built-in commands
void handle_builtin_commands(char** args) {
    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    }
}

// Entry point of the shell program
int main() {
    char input[MAX_INPUT_SIZE]; // Buffer for user input
    char* args[MAX_NUM_ARGUMENTS]; // Argument list for commands
    int should_continue = 1; // Continue flag for shell loop

    while (should_continue) {
        display_prompt(); // Display shell prompt
        if (!fgets(input, sizeof(input), stdin)) {
            break; // Exit on EOF
        }
        
        if (strlen(input) == 0) {
            continue; // Ignore empty input
        }

        parse_input(input, args); // Parse user input
        handle_builtin_commands(args); // Handle built-in commands
        
        execute_command(args); // Execute commands
        memset(input, 0, sizeof(input)); // Clear input buffer
    }
    return 0; // End of program
}