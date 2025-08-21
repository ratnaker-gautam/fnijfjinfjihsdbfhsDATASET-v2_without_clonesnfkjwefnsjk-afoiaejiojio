//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " "

char **split(char *str, char delimiter) {
    char **result = malloc(sizeof(char *));
    int count = 0;
    char *token = strtok(str, delimiter);

    while (token!= NULL) {
        result[count] = token;
        count++;
        token = strtok(NULL, delimiter);
    }

    result[count] = NULL;
    return result;
}

pid_t launch_shell(char **args) {
    pid_t pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Error: Failed to fork\n");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            fprintf(stderr, "Error: Failed to execute command\n");
            exit(EXIT_FAILURE);
        }
    }

    return pid;
}

void handle_input(char *input) {
    char **args = split(input, DELIM);
    pid_t pid = launch_shell(args);

    if (pid > 0) {
        waitpid(pid, NULL, 0);
    }
}

int main(int argc, char *argv[]) {
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strncmp(input, "exit", strlen("exit")) == 0) {
            break;
        }

        handle_input(input);
    }

    return 0;
}