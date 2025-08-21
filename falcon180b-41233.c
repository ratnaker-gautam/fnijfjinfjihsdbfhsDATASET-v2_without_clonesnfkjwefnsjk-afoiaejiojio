//Falcon-180B DATASET v1.0 Category: System administration ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10

char *arguments[MAX_ARGUMENTS];
int argument_count;

void execute_command(char *command) {
    pid_t pid;
    int status;

    argument_count = 0;
    arguments[0] = strtok(command, " ");
    while (arguments[0]!= NULL && argument_count < MAX_ARGUMENTS) {
        arguments[argument_count++] = strtok(NULL, " ");
    }

    switch (pid = fork()) {
        case -1:
            fprintf(stderr, "Error forking process\n");
            exit(1);
        case 0:
            execvp(arguments[0], arguments);
            fprintf(stderr, "Error executing command '%s'\n", command);
            exit(1);
        default:
            waitpid(pid, &status, 0);
            break;
    }
}

void handle_input(char *input) {
    char *command;

    command = strtok(input, ";");
    while (command!= NULL) {
        execute_command(command);
        command = strtok(NULL, ";");
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];

    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        handle_input(input);
    }

    return 0;
}