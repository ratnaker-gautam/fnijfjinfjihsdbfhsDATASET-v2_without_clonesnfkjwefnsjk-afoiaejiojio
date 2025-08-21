//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Buffer size for the input command
#define MAX_INPUT_SIZE 1024
// Number of arguments that can be passed per command
#define MAX_ARG_SIZE 100

void execute_command(char *input);

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Welcome to Shock Shell! 💥\n");
    printf("Type 'exit' to quit.\n");

    while (1) {
        // Display prompt
        printf("ShockShell> ");
        fflush(stdout);

        // Get the input from the user
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Handle EOF or error
        }

        // Remove trailing newline
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting Shock Shell... 💥\n");
            break;
        }

        // Execute the command
        execute_command(input);
    }

    return 0;
}

void execute_command(char *input) {
    char *args[MAX_ARG_SIZE];
    char *token;
    int arg_count = 0;

    // Tokenize the input command
    token = strtok(input, " ");
    while (token != NULL && arg_count < MAX_ARG_SIZE - 1) {
        args[arg_count++] = token;
        token = strtok(NULL, " ");
    }
    args[arg_count] = NULL; // Null-terminate the arguments array

    // Fork a child process
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed! 😱");
        return; 
    } else if (pid == 0) {
        // Child process
        execvp(args[0], args);
        // If execvp returns, there was an error
        perror("Command execution failed! 💥");
        exit(EXIT_FAILURE);
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0); // Wait for child to finish

        // Print exit status
        if (WIFEXITED(status)) {
            printf("Command exited with status: %d\n", WEXITSTATUS(status));
        } else {
            printf("Command terminated abnormally! ⚠️\n");
        }
    }
}