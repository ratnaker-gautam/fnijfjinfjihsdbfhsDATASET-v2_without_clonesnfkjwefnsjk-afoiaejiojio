//Falcon-180B DATASET v1.0 Category: System administration ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 10

int main() {
    pid_t pid;
    int status;

    char command[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGS];
    int num_args = 0;

    while(1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        char *token = strtok(command, " ");
        while(token!= NULL) {
            args[num_args] = token;
            num_args++;
            if(num_args >= MAX_ARGS) {
                printf("Too many arguments! ");
                exit(1);
            }
            token = strtok(NULL, " ");
        }

        pid = fork();
        if(pid == 0) {
            execvp(args[0], args);
            printf("Command not found! ");
            exit(1);
        } else if(pid < 0) {
            printf("Fork failed! ");
            exit(1);
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}