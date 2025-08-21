//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_SIZE 1024
#define MAX_NUM_ARGS 100

void print_prompt() {
    printf("✨ MyAwesomeShell $ ");
}

void parse_command(char* command, char** args) {
    char* token = strtok(command, " \n");
    int position = 0;

    // Loop to split the command into its arguments
    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, " \n");
    }
    args[position] = NULL; // Null terminate the args array
}

void execute_command(char** args) {
    pid_t pid = fork(); // Create a new process

    if (pid < 0) {
        perror("Failed to fork");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // In the child process
        if (execvp(args[0], args) == -1) {
            perror("Command not found");
        }
        exit(EXIT_FAILURE);
    } else {
        // In the parent process
        int status;
        waitpid(pid, &status, 0); // Wait for the child to finish
    }
}

int main() {
    char command[MAX_COMMAND_SIZE];
    char* args[MAX_NUM_ARGS];
    
    printf("🎉 Welcome to MyAwesomeShell! 🎉\n");

    while (1) {
        print_prompt(); // Show the prompt

        // Get the user input
        if (fgets(command, MAX_COMMAND_SIZE, stdin) == NULL) {
            printf("\nExiting MyAwesomeShell. Goodbye!\n");
            exit(EXIT_SUCCESS);
        }

        // If command is "exit", terminate the shell
        if (strcmp(command, "exit\n") == 0) {
            printf("🚀 Exiting MyAwesomeShell. See you next time!\n");
            exit(EXIT_SUCCESS);
        }

        parse_command(command, args); // Parse the command

        // Only execute if there's something to run
        if (args[0] != NULL) {
            execute_command(args); // Execute the command
        }
    }

    return 0; // Should never reach here
}