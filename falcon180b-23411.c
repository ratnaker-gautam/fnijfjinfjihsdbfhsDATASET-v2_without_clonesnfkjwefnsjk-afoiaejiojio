//Falcon-180B DATASET v1.0 Category: System administration ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

int main() {
    char input_line[MAX_COMMAND_LENGTH];
    char *command = NULL;
    char *arguments[MAX_ARGUMENTS];
    int argument_count = 0;
    pid_t pid;
    int status;

    while (1) {
        printf("> ");
        fgets(input_line, MAX_COMMAND_LENGTH, stdin);

        if (strlen(input_line) == 0) {
            continue;
        }

        command = strtok(input_line, DELIM);
        if (command == NULL) {
            printf("Invalid command\n");
            continue;
        }

        argument_count = 0;
        arguments[argument_count++] = command;
        command = strtok(NULL, DELIM);

        while (command!= NULL && argument_count < MAX_ARGUMENTS) {
            arguments[argument_count++] = command;
            command = strtok(NULL, DELIM);
        }

        if (argument_count == 0) {
            printf("Invalid command\n");
            continue;
        }

        pid = fork();
        if (pid == -1) {
            printf("Fork failed\n");
            exit(1);
        } else if (pid == 0) {
            execvp(command, arguments);
            printf("execvp failed\n");
            exit(1);
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}