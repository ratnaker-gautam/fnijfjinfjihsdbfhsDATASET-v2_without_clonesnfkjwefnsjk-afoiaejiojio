//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LINE 1024   // Maximum length of command
#define MAX_ARGS 100    // Maximum number of arguments

// Function to read a command from the user
void read_command(char *command) {
    printf("> ");
    fflush(stdout);
    fgets(command, MAX_LINE, stdin);
    size_t len = strlen(command);
    if (len > 0 && command[len - 1] == '\n') {
        command[len - 1] = '\0';  // Remove newline character
    }
}

// Function to parse the command into arguments
int parse_command(char *command, char **args) {
    int i = 0;
    args[i] = strtok(command, " ");
    while (args[i] != NULL && i < MAX_ARGS - 1) {
        i++;
        args[i] = strtok(NULL, " ");
    }
    args[i] = NULL;  // Last argument must be NULL
    return i;        // Return the number of arguments
}

// Function to execute a command
void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork();  // Create a child process

    if (pid == -1) {
        perror("Error creating process");
        return;
    }
    else if (pid == 0) {
        // In the child process
        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
        }
        exit(EXIT_FAILURE);  // Exit child process on failure
    }
    else {
        // In the parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

// Function to indicate shell exit
void goodbye() {
    printf("Exiting the shell. Goodbye!\n");
}

// Main function for the shell
int main() {
    char command[MAX_LINE];      // Buffer to store the command
    char *args[MAX_ARGS];       // Array to store command arguments

    printf("Welcome to Alan Turing's shell! Type 'exit' to quit.\n");

    while (1) {
        read_command(command);   // Read command from user

        if (strcmp(command, "exit") == 0) { // Check for exit command
            goodbye();
            break;
        }

        int arg_count = parse_command(command, args); // Parse the command
        if (arg_count > 0) {
            execute_command(args); // Execute the parsed command
        }
    }

    return 0; // Exit the shell program
}