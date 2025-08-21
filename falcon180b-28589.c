//Falcon-180B DATASET v1.0 Category: System administration ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 10

int main() {
    char command[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGS];
    int num_args = 0;
    int pid;
    int status;

    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        // Parse command into args
        char *token = strtok(command, " ");
        while (token!= NULL) {
            args[num_args] = token;
            num_args++;
            if (num_args >= MAX_ARGS) {
                printf("Too many arguments.\n");
                exit(1);
            }
            token = strtok(NULL, " ");
        }
        args[num_args] = NULL;

        // Fork a child process to execute the command
        pid = fork();
        if (pid == -1) {
            printf("Fork failed.\n");
            exit(1);
        } else if (pid == 0) {
            // Child process
            execvp(args[0], args);
            printf("execvp failed.\n");
            exit(1);
        } else {
            // Parent process
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}