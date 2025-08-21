//Falcon-180B DATASET v1.0 Category: System administration ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 100

char *args[MAX_ARGS];
int num_args;

void split_command(char *command) {
    char *token;
    int i = 0;
    args[i] = strtok(command, " ");
    while ((token = strtok(NULL, " "))!= NULL) {
        if (i >= MAX_ARGS - 1) {
            printf("Error: Too many arguments.\n");
            exit(1);
        }
        args[++i] = token;
    }
    num_args = i;
}

int launch_process(char *command) {
    pid_t pid;
    int status;

    if (num_args == 0) {
        printf("Error: Empty command.\n");
        return 1;
    }

    pid = fork();
    if (pid == 0) {
        execvp(args[0], args);
        printf("Error: Failed to execute command.\n");
        exit(1);
    } else if (pid < 0) {
        printf("Error: Failed to fork.\n");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
        return WEXITSTATUS(status);
    }
}

int main(int argc, char *argv[]) {
    char input[MAX_COMMAND_LENGTH];

    printf("Enter commands to execute. Type 'exit' to quit.\n");

    while (1) {
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        if (strcmp(input, "exit\n") == 0) {
            break;
        }
        split_command(input);
        launch_process(input);
    }

    return 0;
}