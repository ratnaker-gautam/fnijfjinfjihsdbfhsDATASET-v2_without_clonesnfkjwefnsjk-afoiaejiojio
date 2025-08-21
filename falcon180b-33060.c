//Falcon-180B DATASET v1.0 Category: System administration ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 16

int execute_command(char* command, char** args) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid == -1) {
        printf("Error forking process\n");
        return -1;
    } else if (pid == 0) {
        if (execvp(command, args) == -1) {
            printf("Error executing command\n");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }

    return status;
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char* command;
    char* args[MAX_ARGS];
    int num_args;
    int status;

    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        command = strtok(input, " ");
        num_args = 0;

        while (command!= NULL) {
            args[num_args] = command;
            num_args++;
            command = strtok(NULL, " ");
        }

        status = execute_command(args[0], args);

        if (status == -1) {
            printf("Error executing command\n");
        } else if (status == 0) {
            printf("Command executed successfully\n");
        } else {
            printf("Command exited with status %d\n", status);
        }
    }

    return 0;
}