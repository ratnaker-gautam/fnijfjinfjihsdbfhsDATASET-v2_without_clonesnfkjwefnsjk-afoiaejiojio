//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100

void print_welcome_message() {
    printf("\nWelcome to the Gentle Shell!\n");
    printf("Feel free to explore and execute your commands with peace of mind.\n");
    printf("Type 'exit' to leave. \n");
}

void parse_input(char* input, char** args) {
    int index = 0;
    char* token = strtok(input, " \n");
    
    while (token != NULL) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL; // Terminate the args array
}

void execute_command(char** args) {
    if (args[0] == NULL) {
        return; // No command entered
    }

    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "cd: missing argument\n");
        } else if (chdir(args[1]) != 0) {
            perror("cd error");
        }
        return;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        return;
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
        }
        exit(EXIT_FAILURE); // Exit if exec fails
    } else {
        // Parent process
        wait(NULL); // Wait for child process to finish
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char* args[MAX_ARG_SIZE];

    print_welcome_message();

    while (1) {
        printf("\n> "); // Display prompt
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nEnd of input. Exiting peacefully...\n");
            break; // End of input
        }
        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting the Gentle Shell. Have a wonderful day!\n");
            break; // Exit command
        }

        parse_input(input, args);
        execute_command(args);
    }

    return 0;
}