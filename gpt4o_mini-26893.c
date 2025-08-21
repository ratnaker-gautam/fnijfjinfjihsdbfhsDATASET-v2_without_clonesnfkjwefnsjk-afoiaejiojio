//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_NUM_ARGS 128

void print_prompt() {
    printf("SHOCKED_SHELL> ");
}

void execute_command(char *command) {
    char *args[MAX_NUM_ARGS];
    char *token = strtok(command, " \n");
    
    int idx = 0;
    while (token != NULL && idx < MAX_NUM_ARGS - 1) {
        args[idx++] = token;
        token = strtok(NULL, " \n");
    }
    args[idx] = NULL;

    pid_t pid = fork();
    if (pid == 0) {
        // In child process
        if (execvp(args[0], args) < 0) {
            perror("Error executing command");
            exit(EXIT_FAILURE);
        }
    } else if (pid < 0) {
        perror("Error forking");
    } else {
        // In parent process
        wait(NULL);
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Welcome to the SHOCKED_SHELL!\n");
    printf("Type 'exit' to leave this shell.\n");

    while (1) {
        print_prompt();
        if(fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
            perror("Error reading input");
            continue;
        }

        // Check for exit command
        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting SHOCKED_SHELL... 😱\n");
            break;
        }

        // Cleaning input by removing new line character if present
        input[strcspn(input, "\n")] = 0;

        // Error handling for empty input
        if (strlen(input) == 0) {
            printf("You haven't typed anything! Try again... 😨\n");
            continue;
        }

        printf("Executing: %s...\n", input);
        execute_command(input);
    }

    return 0;
}