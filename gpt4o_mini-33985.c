//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_NUM_ARGUMENTS 100

void execute_command(char **arguments) {
    if (strcmp(arguments[0], "exit") == 0) {
        printf("Goodbye!\n");
        exit(0);
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child process
        if (execvp(arguments[0], arguments) == -1) {
            perror("Command execution failed");
            exit(1);
        }
    } else {
        // Parent process
        wait(NULL);
    }
}

void prompt() {
    printf("ArtisticShell> ");
}

void read_input(char *input_buffer) {
    fgets(input_buffer, MAX_INPUT_SIZE, stdin);
    input_buffer[strcspn(input_buffer, "\n")] = 0; // Remove the newline character
}

void parse_input(char *input_buffer, char **arguments) {
    int position = 0;
    char *token = strtok(input_buffer, " ");
    while (token != NULL && position < MAX_NUM_ARGUMENTS - 1) {
        arguments[position++] = token;
        token = strtok(NULL, " ");
    }
    arguments[position] = NULL; // Null-terminate the array of arguments
}

int main() {
    char input_buffer[MAX_INPUT_SIZE];
    char *arguments[MAX_NUM_ARGUMENTS];

    printf("Welcome to ArtisticShell - A Creative Command Line Interface!\n");
    printf("Type 'exit' to leave this whimsical world.\n");

    while (1) {
        prompt();
        read_input(input_buffer);
        parse_input(input_buffer, arguments);
        if (arguments[0] != NULL) { // If there is an input command
            execute_command(arguments);
        }
    }
    return 0;
}