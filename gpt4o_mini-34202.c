//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_SIZE 1024
#define MAX_ARG_SIZE 100

// Function to display the shell prompt
void display_prompt() {
    printf("myshell> ");
}

// Function to parse the input command into arguments
void parse_input(char *input, char **args) {
    char *token;
    int index = 0;

    token = strtok(input, " \n");
    while (token != NULL && index < MAX_ARG_SIZE - 1) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL; // NULL terminate the array of arguments
}

// Function to execute the command
void execute_command(char **args) {
    pid_t pid = fork();

    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) < 0) {
            perror("myshell");
        }
        exit(EXIT_FAILURE); // Exit child process on error
    } else if (pid < 0) {
        perror("myshell");
    } else {
        // Parent process
        wait(NULL); // Wait for child process to complete
    }
}

int main() {
    char input[MAX_CMD_SIZE];
    char *args[MAX_ARG_SIZE];

    while (1) {
        display_prompt();
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("myshell");
            continue;
        }

        // Check for exit command
        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting shell...\n");
            break;
        }

        parse_input(input, args);
        if (args[0] != NULL) {
            execute_command(args);
        }
    }

    return 0;
}