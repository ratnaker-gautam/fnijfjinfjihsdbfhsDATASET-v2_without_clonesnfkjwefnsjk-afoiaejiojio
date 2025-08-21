//MISTRAL-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_INPUT_SIZE 256
#define MAX_NUM_COMMANDS 10
#define MAX_NUM_ARGS 64
#define MAX_NUM_TOKENS 128

// Function to handle signals
void sigint_handler(int signal) {
    printf("\nExiting...\n");
    exit(0);
}

// Function to parse the input line into tokens
int parse_input(char *line, char **tokens, int *num_tokens) {
    char *token = strtok(line, " \t\r\n");
    int i = 0;

    while (token != NULL) {
        tokens[i++] = token;
        token = strtok(NULL, " \t\r\n");

        if (i >= *num_tokens) {
            *num_tokens = i * 2; // Double the size of the array
            tokens = (char **)realloc(tokens, (*num_tokens) * sizeof(char *));
        }
    }

    tokens[i] = NULL;
    *num_tokens = i;
    return 0;
}

// Function to execute the given command
int execute_command(char **args) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid == 0) { // Child process
        if (execvp(args[0], args) < 0) {
            perror("Error executing command");
            exit(1);
        }
    } else if (pid > 0) { // Parent process
        wait(&status);
    } else { // Fork failed
        perror("Error forking process");
        exit(1);
    }

    return 0;
}

// Main function to read the input and execute the commands
int main() {
    char input[MAX_INPUT_SIZE];
    char *tokens[MAX_NUM_ARGS];
    int num_tokens = 0;
    int i, status;

    // Install signal handler for INT (Ctrl+C)
    signal(SIGINT, sigint_handler);

    while (1) {
        printf("myShell> ");
        bzero(input, MAX_INPUT_SIZE);
        fgets(input, MAX_INPUT_SIZE, stdin);

        // Remove the newline character from the input
        if (input[strlen(input)-1] == '\n') {
            input[strlen(input)-1] = '\0';
        }

        // Parse the input line into tokens
        if (parse_input(input, tokens, &num_tokens) < 0) {
            perror("Error parsing input line");
            continue;
        }

        // Execute the command
        if (execute_command(tokens) < 0) {
            perror("Error executing command");
            continue;
        }

        // Free the memory allocated for tokens
        for (i = 0; i < num_tokens; i++) {
            free(tokens[i]);
        }
        free(tokens);
    }

    return 0;
}