//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_NUM_ARGS 100

void print_prompt() {
    printf("myshell> ");
    fflush(stdout);
}

void parse_command(char *input, char **args) {
    int i = 0;
    char *token = strtok(input, " \n");
    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL;  // Null-terminate the array of arguments
}

void execute_command(char **args) {
    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork Failed");
        return;
    }
    if (pid == 0) {
        // In child process
        if (execvp(args[0], args) == -1) {
            perror("Command execution failed");
        }
        exit(EXIT_FAILURE);
    } else {
        // In parent process
        wait(NULL);  // Wait for child process to complete
    }
}

void handle_input(char *input) {
    char *args[MAX_NUM_ARGS];
    parse_command(input, args);
    if (args[0] != NULL) {  // Avoid executing empty commands
        execute_command(args);
    }
}

int main() {
    char input[MAX_CMD_LENGTH];

    while (1) {
        print_prompt();
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\n");
            break;  // Exit on EOF
        }
        handle_input(input);
    }

    return 0;
}