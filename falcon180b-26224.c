//Falcon-180B DATASET v1.0 Category: System administration ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 10

int main(int argc, char *argv[]) {
    pid_t pid;
    int status;
    char input_buffer[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGS];
    int num_args;

    printf("Welcome to the shell!\n");

    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        num_args = parse_command(input_buffer, args);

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

int parse_command(char *input_buffer, char *args[]) {
    char *token;
    int num_args = 0;

    token = strtok(input_buffer, " ");
    while (token!= NULL) {
        args[num_args] = token;
        num_args++;
        token = strtok(NULL, " ");
    }

    return num_args;
}