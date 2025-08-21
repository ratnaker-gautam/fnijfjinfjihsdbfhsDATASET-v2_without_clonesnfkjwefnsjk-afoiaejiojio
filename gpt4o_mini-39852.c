//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_NUM_ARGS 100

// Function to read input from the user
void read_input(char *input) {
    printf("mysh> ");
    fflush(stdout);
    fgets(input, MAX_INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
}

// Function to parse the input into commands and arguments
int parse_input(char *input, char **args) {
    int count = 0;
    char *token = strtok(input, " ");
    while (token != NULL && count < MAX_NUM_ARGS) {
        args[count++] = token;
        token = strtok(NULL, " ");
    }
    args[count] = NULL; // NULL-terminate the array of arguments
    return count;
}

// Function to execute commands
void execute_command(char **args) {
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else { // Parent process
        wait(NULL); // Wait for the child process to complete
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_NUM_ARGS];

    while (1) {
        read_input(input);

        // If input is "exit", terminate the shell
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the shell. Goodbye!\n");
            break;
        }

        // Parse the input into commands and arguments
        int arg_count = parse_input(input, args);
        if (arg_count > 0) {
            execute_command(args);
        }
    }

    return 0;
}