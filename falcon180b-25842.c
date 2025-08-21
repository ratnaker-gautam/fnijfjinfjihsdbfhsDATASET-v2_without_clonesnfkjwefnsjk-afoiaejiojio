//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " "

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGUMENTS];
    int num_args;
    pid_t pid;
    int status;
    int fd;

    printf("Enter commands, followed by newline. Type 'exit' to quit.\n");

    while (1) {
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        if (strcmp(input, "exit") == 0) {
            break;
        }

        num_args = parse_command(input, args);
        if (num_args == 0) {
            continue;
        }

        pid = fork();
        if (pid == -1) {
            perror("fork");
            exit(1);
        } else if (pid == 0) {
            execvp(args[0], args);
            perror("execvp");
            exit(1);
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}

int parse_command(char *command, char *args[]) {
    int num_args = 0;
    char *token;

    token = strtok(command, DELIM);
    while (token!= NULL) {
        args[num_args] = token;
        num_args++;
        if (num_args >= MAX_ARGUMENTS) {
            break;
        }
        token = strtok(NULL, DELIM);
    }

    args[num_args] = NULL;
    return num_args;
}