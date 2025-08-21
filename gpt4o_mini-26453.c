//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_ARGS 64

void print_prompt() {
    printf("my_shell> ");
}

void execute_command(char** args) {
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Failed to fork");
        return;
    } 
    else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) < 0) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } 
    else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void parse_input(char* input, char** args) {
    char* token = strtok(input, " \n");
    int position = 0;

    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, " \n");
    }
    args[position] = NULL; // Last argument must be NULL for execvp
}

int main() {
    char input[MAX_CMD_LENGTH];
    char* args[MAX_ARGS];

    while (1) {
        print_prompt();
        
        // Getting user input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue; // Handles EOF or other read errors
        }
        
        // If input is empty, continue to prompt
        if (strcmp(input, "\n") == 0) {
            continue;
        }

        parse_input(input, args);

        // Handling "exit" command to terminate shell
        if (args[0] != NULL && strcmp(args[0], "exit") == 0) {
            printf("Exiting shell...\n");
            break; // Exit the loop to leave the shell
        }

        // Execute command
        execute_command(args);
    }

    return 0;
}