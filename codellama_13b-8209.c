//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: unmistakable
/*
 * C Basic Unix-like Shell
 *
 * This program is a basic implementation of a Unix-like shell
 * that allows the user to interact with the operating system
 * using a command-line interface.
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 256
#define MAX_ARGUMENTS 16

typedef struct {
    char *command;
    char *arguments[MAX_ARGUMENTS];
} command_t;

void print_prompt(void) {
    printf("$ ");
}

int parse_command(char *line, command_t *command) {
    char *token;
    int argc = 0;

    token = strtok(line, " ");
    while (token != NULL) {
        command->arguments[argc] = token;
        argc++;
        token = strtok(NULL, " ");
    }

    command->command = command->arguments[0];
    return argc;
}

void execute_command(command_t *command) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(command->command, command->arguments) == -1) {
            printf("Invalid command\n");
            exit(1);
        }
    } else {
        // Parent process
        wait(&status);
    }
}

int main(void) {
    char line[MAX_COMMAND_LENGTH];
    command_t command;

    while (1) {
        print_prompt();
        fgets(line, sizeof(line), stdin);

        if (parse_command(line, &command) == 0) {
            continue;
        }

        execute_command(&command);
    }

    return 0;
}