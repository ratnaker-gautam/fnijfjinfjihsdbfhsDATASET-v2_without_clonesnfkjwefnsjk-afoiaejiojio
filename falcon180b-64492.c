//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

// Function Prototypes
void execute_command(char *command);
char **split_command(char *command);
void print_prompt(void);

// Global Variables
char **environ;

int main(void) {
    char input[MAX_COMMAND_LENGTH];
    char **args;

    environ = malloc(1024 * sizeof(char*)); // Allocate memory for environment variables

    for (int i = 0; i < 1024; i++) {
        environ[i] = NULL; // Initialize all environment variables to NULL
    }

    // Set some default environment variables
    environ[0] = strdup("PATH=/bin:/usr/bin");
    environ[1] = strdup("HOME=/home/user");

    print_prompt();

    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        args = split_command(input);
        execute_command(args[0]);
    }

    return 0;
}

void execute_command(char *command) {
    pid_t pid;
    int status;

    if (command[0] == '\0') {
        return;
    }

    pid = fork();

    if (pid == 0) {
        if (execvp(command, NULL) == -1) {
            perror("Error");
            exit(1);
        }
    } else if (pid < 0) {
        perror("Error");
    } else {
        waitpid(pid, &status, 0);
    }
}

char **split_command(char *command) {
    char *token;
    int argc = 0;
    char **args = malloc(1024 * sizeof(char*));

    token = strtok(command, DELIM);

    while (token!= NULL) {
        args[argc++] = token;
        token = strtok(NULL, DELIM);
    }

    args[argc] = NULL;

    return args;
}

void print_prompt(void) {
    printf("> ");
}