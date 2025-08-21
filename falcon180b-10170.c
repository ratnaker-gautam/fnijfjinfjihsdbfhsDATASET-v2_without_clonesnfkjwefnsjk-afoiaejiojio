//Falcon-180B DATASET v1.0 Category: System administration ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <wait.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 50
#define DELIM " \t\r\n\a"

void execute_command(char **args) {
    pid_t pid;
    int status;

    if (args[0] == NULL) {
        fprintf(stderr, "Error: Command not found.\n");
        return;
    }

    pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Error: Fork failed: %s\n", strerror(errno));
        return;
    } else if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            fprintf(stderr, "Error: Execvp failed: %s\n", strerror(errno));
            exit(EXIT_FAILURE);
        }
    } else {
        waitpid(pid, &status, 0);
    }
}

void handle_input(char *input) {
    char *token;
    char *args[MAX_ARGUMENTS];
    int argc = 0;

    token = strtok(input, DELIM);

    while (token!= NULL && argc < MAX_ARGUMENTS) {
        args[argc++] = token;
        token = strtok(NULL, DELIM);
    }

    if (argc == 0) {
        return;
    }

    args[argc] = NULL;
    execute_command(args);
}

int main() {
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        handle_input(input);
    }

    return 0;
}