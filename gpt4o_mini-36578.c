//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARGS 100

void print_welcome() {
    printf("\nWelcome to HappyShell! 😊\n");
    printf("Type your commands below, and let's have fun! 🎉\n");
    printf("Type 'exit' to leave. Have a great day! ☀️\n");
}

void parse_input(char *input, char **args) {
    char *token = strtok(input, " \n");
    int index = 0;
    while (token != NULL && index < MAX_ARGS - 1) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL;
}

void execute_command(char **args) {
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Error executing command");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("Failed to fork");
    } else {
        // Parent process
        wait(NULL);
    }
}

void run_shell() {
    char input[MAX_CMD_LENGTH];
    char *args[MAX_ARGS];

    while (1) {
        printf("\n💻 HappyShell> ");
        fflush(stdout);
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Exit on CTRL+D
        }

        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using HappyShell! Goodbye! 👋\n");
            break;
        }

        parse_input(input, args);
        execute_command(args);
    }
}

int main() {
    print_welcome();
    run_shell();
    return 0;
}