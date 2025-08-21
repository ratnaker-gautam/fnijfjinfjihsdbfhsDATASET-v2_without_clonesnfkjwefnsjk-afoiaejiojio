//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_CMD_SIZE 100
#define MAX_ARG_SIZE 10

void display_prompt() {
    printf("retro-shell> ");
    fflush(stdout);
}

void parse_input(char *input, char **args) {
    char *token;
    int index = 0;

    token = strtok(input, " \n");
    while (token != NULL && index < MAX_ARG_SIZE) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL; // Last argument should be NULL for execvp
}

void execute_command(char **args) {
    pid_t pid = fork();

    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("retro-shell");
        }
        exit(EXIT_FAILURE); // Exit child if exec fails
    } else if (pid < 0) {
        perror("retro-shell: fork failed");
    } else { // Parent process
        wait(NULL); // Wait for child to complete
    }
}

void display_help() {
    printf("Welcome to the Retro Shell!\n");
    printf("Built-in commands:\n");
    printf("  help            Display this help message\n");
    printf("  exit            Exit the shell\n");
    printf("\n");
}

int main() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARG_SIZE];

    printf("Welcome to Retro Shell! Type 'help' for commands.\n");
    while (1) {
        display_prompt();
        if (!fgets(input, MAX_INPUT_SIZE, stdin)) {
            break; // Exit on EOF
        }

        // Remove trailing newline
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        if (strcmp(input, "exit") == 0) {
            printf("Goodbye!\n");
            break; // Exit the shell
        } else if (strcmp(input, "help") == 0) {
            display_help();
            continue; // Show help
        }

        // Parse and execute command
        parse_input(input, args);
        if (args[0] != NULL) { // Check if any command was entered
            execute_command(args);
        }
    }

    return 0;
}