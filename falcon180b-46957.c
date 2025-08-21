//Falcon-180B DATASET v1.0 Category: System administration ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 10
#define DELIM " "

char *args[MAX_ARGS];
int num_args;
char command[MAX_COMMAND_LENGTH];

void execute_command(char **args) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid == 0) {
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } else if (pid < 0) {
        perror("fork");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
    }
}

void process_input(char *input) {
    char *token;
    int i = 0;

    strcpy(command, input);
    token = strtok(command, DELIM);

    while (token!= NULL && i < MAX_ARGS - 1) {
        args[i] = token;
        i++;
        token = strtok(NULL, DELIM);
    }

    num_args = i;
    execute_command(args);
}

int main() {
    char input[MAX_COMMAND_LENGTH];

    printf("Enter command: ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    process_input(input);

    return 0;
}