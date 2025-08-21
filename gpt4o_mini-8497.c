//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_COMMAND_SIZE 1024
#define MAX_ARGUMENTS 100

void execute_command(char **arguments) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process
        if (execvp(arguments[0], arguments) == -1) {
            perror("Execution failed");
        }
        exit(EXIT_FAILURE);
    } else {
        // Parent process
        wait(NULL);
    }
}

void parse_command(char *command, char **arguments) {
    char *token;
    int index = 0;

    token = strtok(command, " \n");
    while (token != NULL) {
        arguments[index++] = token;
        token = strtok(NULL, " \n");
    }

    arguments[index] = NULL; // Null terminate the array
}

void print_prompt() {
    char cwd[MAX_COMMAND_SIZE];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("shell:%s$ ", cwd);
    } else {
        perror("getcwd() error");
    }
}

int main() {
    char command[MAX_COMMAND_SIZE];
    char *arguments[MAX_ARGUMENTS];

    printf("Welcome to the Simple Unix-like Shell!\n");
    printf("Type 'exit' to quit the shell.\n");

    while (1) {
        print_prompt();
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("fgets failed");
            continue;
        }

        // Exit command
        if (strncmp(command, "exit", 4) == 0) {
            break;
        }

        parse_command(command, arguments);
        
        if (arguments[0] != NULL) {
            execute_command(arguments);
        }
    }

    printf("Exiting the Shell. Goodbye!\n");
    return 0;
}