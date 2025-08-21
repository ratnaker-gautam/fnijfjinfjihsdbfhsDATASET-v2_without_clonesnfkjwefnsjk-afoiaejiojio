//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100

void execute_command(char **args) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void parse_input(char *input, char **args) {
    while (*input != '\0') {
        while (*input == ' ') input++;  // Skip spaces
        *args++ = input;                  // Save argument start
        
        while (*input != ' ' && *input != '\0') input++; // Find end of argument
        if (*input == '\0') break;       // End of input
        *input++ = '\0';                  // Null-terminate the string
    }
    *args = NULL;  // End of argument list
}

void display_prompt() {
    printf("myshell> ");
}

int main() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARG_SIZE];

    while (1) {
        display_prompt();
        if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
            printf("\n");
            break;  // Exit on Ctrl+D
        }
        
        // Remove trailing newline
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        if (strcmp(input, "exit") == 0) {
            break;  // Exit the shell
        }

        parse_input(input, args);
        
        if (args[0] != NULL) {
            execute_command(args);
        }
    }

    printf("Exiting shell...\n");
    return 0;
}