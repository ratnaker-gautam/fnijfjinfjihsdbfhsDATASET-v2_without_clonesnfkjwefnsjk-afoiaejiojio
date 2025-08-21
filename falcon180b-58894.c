//Falcon-180B DATASET v1.0 Category: System administration ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 1024

char *arguments[MAX_ARGUMENTS];
int argument_count = 0;

void execute_command(char *command) {
    pid_t pid;
    int status;

    if (command == NULL) {
        return;
    }

    argument_count = 0;
    arguments[0] = strtok(command, " ");

    while (arguments[0]!= NULL) {
        argument_count++;
        arguments[argument_count] = strtok(NULL, " ");
    }

    pid = fork();

    if (pid == -1) {
        printf("Error forking process.\n");
        exit(1);
    } else if (pid == 0) {
        execvp(arguments[0], arguments);
        exit(1);
    } else {
        waitpid(pid, &status, 0);
    }
}

void handle_input(char *input) {
    char *token = strtok(input, ";");

    while (token!= NULL) {
        execute_command(token);
        token = strtok(NULL, ";");
    }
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