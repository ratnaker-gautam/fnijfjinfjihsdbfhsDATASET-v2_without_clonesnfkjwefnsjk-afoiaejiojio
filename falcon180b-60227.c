//Falcon-180B DATASET v1.0 Category: System administration ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " "

int main(int argc, char *argv[]) {
    pid_t pid;
    int status;
    char input_buffer[MAX_COMMAND_LENGTH];
    char *command_tokens[MAX_ARGUMENTS];
    int num_tokens;

    printf("Entering interactive mode...\n");

    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        // Remove newline character from input
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        // Tokenize input
        num_tokens = tokenize(input_buffer, command_tokens);

        // Check if input is empty
        if (num_tokens == 0)
            continue;

        // Fork child process
        pid = fork();

        // Check if fork failed
        if (pid == -1) {
            perror("fork");
            exit(1);
        }

        // If parent process
        if (pid > 0) {
            // Wait for child process to finish
            waitpid(pid, &status, 0);
        }
        // If child process
        else {
            // Execute command
            execvp(command_tokens[0], command_tokens);

            // If execvp failed, print error message and exit
            perror("execvp");
            exit(1);
        }
    }

    return 0;
}

// Function to tokenize input
int tokenize(char *input, char **tokens) {
    int num_tokens = 0;
    char *token;

    // Find first token
    token = strtok(input, DELIM);

    // Loop through remaining tokens
    while (token!= NULL) {
        tokens[num_tokens] = token;
        num_tokens++;

        // Find next token
        token = strtok(NULL, DELIM);
    }

    return num_tokens;
}