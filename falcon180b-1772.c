//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"
#define PATH_DELIM ":"

char *split_string(char *str, char delimiter) {
    char *token = strtok(str, delimiter);
    return token;
}

int execute_command(char **args) {
    pid_t pid;
    int status;

    if (args[0] == NULL) {
        fprintf(stderr, "Error: Command not found.\n");
        return 1;
    }

    if (strcmp(args[0], "exit") == 0) {
        return 0;
    }

    pid = fork();

    if (pid == -1) {
        perror("Fork Failed");
        return 1;
    } else if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            perror("Exec Failed");
            exit(1);
        }
    } else {
        waitpid(pid, &status, WUNTRACED);
    }

    return 0;
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGUMENTS];
    int num_args;
    char *delimiter = DELIM;
    pid_t pid;
    int status;

    printf("Welcome to the Shell!\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        num_args = 0;
        args[num_args] = split_string(input, delimiter);

        while (args[num_args]!= NULL) {
            num_args++;
            args[num_args] = split_string(NULL, delimiter);
        }

        if (num_args == 0) {
            continue;
        }

        pid = fork();

        if (pid == -1) {
            perror("Fork Failed");
            exit(1);
        } else if (pid == 0) {
            execute_command(args);
            exit(0);
        } else {
            waitpid(pid, &status, WUNTRACED);
        }
    }

    return 0;
}