//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_NUM_ARGS 10

void print_prompt() {
    char cwd[MAX_CMD_LENGTH];
    getcwd(cwd, sizeof(cwd));
    printf("%s$ ", cwd);
}

void parse_command(char *command, char **arguments) {
    char *token;
    int index = 0;

    token = strtok(command, " \n");
    while (token != NULL && index < MAX_NUM_ARGS) {
        arguments[index++] = token;
        token = strtok(NULL, " \n");
    }
    arguments[index] = NULL; // Null terminate the argument list
}

void execute_command(char **arguments) {
    pid_t pid = fork();

    if (pid == -1) {
        perror("Fork failed");
        return;
    } else if (pid == 0) {
        // Child process
        if (execvp(arguments[0], arguments) == -1) {
            perror("Command execution failed");
        }
        exit(EXIT_FAILURE); // Exit child process if exec fails
    } else {
        // Parent process waits for the child to finish
        int status;
        waitpid(pid, &status, 0);
    }
}

int main() {
    char command[MAX_CMD_LENGTH];
    char *arguments[MAX_NUM_ARGS];
    
    printf("Welcome to MySimpleShell! Type 'exit' to quit.\n");

    while (1) {
        print_prompt();
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break; // EOF or error
        }

        // Exit command
        if (strcmp(command, "exit\n") == 0) {
            break;
        }

        parse_command(command, arguments);

        // Check for empty command
        if (arguments[0] == NULL) {
            continue;
        }

        execute_command(arguments);
    }

    printf("Exiting MySimpleShell. Goodbye!\n");
    return 0;
}