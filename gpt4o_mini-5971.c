//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 100

void print_prompt() {
    printf("my_shell> ");
}

void parse_command(char *cmd, char **args) {
    char *token;
    int index = 0;

    // Split the command into tokens based on spaces
    token = strtok(cmd, " \n");
    while (token != NULL && index < MAX_ARGS - 1) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL;  // NULL-terminate the args array
}

int main() {
    char cmd[MAX_CMD_LEN];     // Buffer to hold the command
    char *args[MAX_ARGS];      // Array to hold command arguments
    pid_t pid;                 // Process ID for child process
    int status;                // For storing the exit status of the child

    while (1) {                // Main loop for the shell
        print_prompt();        // Display shell prompt
        if (fgets(cmd, sizeof(cmd), stdin) == NULL) {
            perror("fgets failed"); // Error handling for input
            continue;
        }

        // Check for the exit command
        if (strcmp(cmd, "exit\n") == 0) {
            printf("Exiting shell...\n");
            break;
        }

        parse_command(cmd, args);  // Parse the command into arguments

        // Create a child process to execute the command
        pid = fork();
        if (pid < 0) {
            perror("fork failed"); // Error handling for fork failure
            continue;
        } else if (pid == 0) {  // Child process
            if (execvp(args[0], args) == -1) { // Execute the command
                perror("exec failed"); // Error handling for exec failure
            }
            exit(EXIT_FAILURE);  // Exit child if exec fails
        } else {                // Parent process
            // Wait for the child process to finish
            do {
                waitpid(pid, &status, WUNTRACED);
            } while (!WIFEXITED(status) && !WIFSIGNALED(status));
        }
    }

    return 0; // Exit the shell
}