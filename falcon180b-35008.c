//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

// Function prototypes
char *my_strtok(char *str, const char *delim);
int execute_command(char **args);
void print_prompt(void);

int main(void) {
    char input[MAX_COMMAND_LENGTH];
    char *command = NULL;
    char **args = NULL;
    int status;

    print_prompt();

    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        command = my_strtok(input, DELIM);

        if (command == NULL) {
            continue;
        }

        args = malloc(sizeof(char *) * (strlen(command) + 1));
        args[0] = command;
        args[strlen(command)] = NULL;

        status = execute_command(args);

        if (status == 0) {
            printf("Command executed successfully.\n");
        } else {
            printf("Command execution failed.\n");
        }

        free(args);
        args = NULL;
    }

    return 0;
}

// my_strtok - A modified version of strtok that doesn't modify the original string
char *my_strtok(char *str, const char *delim) {
    char *token = strtok(str, delim);
    char *ret = strdup(token);
    return ret;
}

// execute_command - Executes a command and returns its exit status
int execute_command(char **args) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid == 0) {
        // Child process
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } else if (pid < 0) {
        // Error forking
        perror("fork");
        return -1;
    } else {
        // Parent process
        waitpid(pid, &status, 0);
        return status;
    }
}

// print_prompt - Prints the shell prompt
void print_prompt(void) {
    printf("> ");
}