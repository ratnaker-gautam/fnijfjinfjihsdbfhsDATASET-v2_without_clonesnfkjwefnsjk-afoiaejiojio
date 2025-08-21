//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_SIZE 1024
#define MAX_ARGS 100

void print_welcome_message() {
    printf("*****************************\n");
    printf("***** Welcome to Happy Shell *****\n");
    printf("*****************************\n");
}

void print_prompt() {
    printf("\nHappyShell> ");
}

void execute_command(char **args) {
    pid_t pid = fork();

    if (pid == -1) {
        perror("Fork failed!");
        return;
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Error executing command");
        }
        exit(EXIT_FAILURE);
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void parse_command(char *input, char **args) {
    char *token = strtok(input, " \n");
    int index = 0;

    while (token != NULL && index < MAX_ARGS - 1) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL; // Last argument should be NULL for execvp
}

int main() {
    char input[MAX_CMD_SIZE];
    char *args[MAX_ARGS];

    print_welcome_message();

    while (1) {
        print_prompt();
        if (fgets(input, MAX_CMD_SIZE, stdin) == NULL) {
            printf("\nGoodbye! Thank you for using Happy Shell!\n");
            break;
        }

        // If the input is "exit" in any case, terminate the shell.
        if (strcasecmp(input, "exit\n") == 0) {
            printf("Exiting Happy Shell... Have a joyous day!\n");
            break;
        }

        parse_command(input, args);
        
        // Check if any command was entered
        if (args[0] != NULL) {
            execute_command(args);
        }
    }

    return 0;
}