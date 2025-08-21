//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_NUM_ARGUMENTS 10

void parse_command(char *command, char **args) {
    char *token = strtok(command, " \n");
    int index = 0;

    while (token != NULL && index < MAX_NUM_ARGUMENTS) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL; // NULL-terminate the arguments list
}

void execute_command(char **args) {
    pid_t pid = fork();

    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("shell");
        }
        exit(EXIT_FAILURE); // Exit child process if exec fails
    } else if (pid < 0) {
        perror("shell");
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void print_welcome_message() {
    printf("Welcome to My Simple Shell!\n");
    printf("Type 'exit' to terminate the shell.\n");
}

int main() {
    char command[MAX_COMMAND_LENGTH];
    char *args[MAX_NUM_ARGUMENTS];

    print_welcome_message();

    while (1) {
        printf("myshell> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("shell");
            continue; // error handling for fgets
        }

        // Check for exit command
        if (strcmp(command, "exit\n") == 0) {
            printf("Exiting shell. Goodbye!\n");
            break;
        }

        // Parse command
        parse_command(command, args);

        // If there are arguments, execute the command
        if (args[0] != NULL) {
            execute_command(args);
        }
    }

    return 0;
}