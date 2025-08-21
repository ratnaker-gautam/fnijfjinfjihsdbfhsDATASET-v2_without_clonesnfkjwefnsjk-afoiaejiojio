//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_NUM_ARGS 10

void execute_command(char **args) {
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Error executing command");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("Fork failed");
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void parse_command(char *input, char **args) {
    char *token;
    int position = 0;

    // Tokenize the input string
    token = strtok(input, " \n");
    while (token != NULL && position < MAX_NUM_ARGS - 1) {
        args[position++] = token;
        token = strtok(NULL, " \n");
    }
    args[position] = NULL; // Null-terminated array
}

void print_prompt() {
    printf("scientific_shell> ");
    fflush(stdout);
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *args[MAX_NUM_ARGS];

    printf("Welcome to the Scientific Shell!\n");
    printf("Type 'exit' to quit.\n");

    while (1) {
        print_prompt();
        if (fgets(input, sizeof(input), stdin) == NULL) {
            // Handle end of input (CTRL+D)
            break;
        }

        // Exit command
        if (strncmp(input, "exit", 4) == 0) {
            break;
        }

        parse_command(input, args);
        if (args[0] != NULL) {
            execute_command(args);
        }
    }

    printf("Exiting Scientific Shell. Goodbye!\n");
    return 0;
}