//Falcon-180B DATASET v1.0 Category: System administration ; Style: calm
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
#define DELIM " \t\r\n\a"

char **split_command(char *command) {
    char **args = malloc(MAX_ARGS * sizeof(char*));
    int argc = 0;
    char *delim = strdup(DELIM);
    char *token = strtok(command, delim);

    while (token!= NULL) {
        args[argc++] = token;
        token = strtok(NULL, delim);
    }

    args[argc] = NULL;
    free(delim);
    return args;
}

int execute_command(char **args) {
    pid_t pid;
    int status;

    if (args[0] == NULL) {
        fprintf(stderr, "No command specified.\n");
        return 1;
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
        return WEXITSTATUS(status);
    }
}

int main(int argc, char *argv[]) {
    char input[MAX_COMMAND_LENGTH];
    char **args;
    int status;

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        status = execute_command(split_command(input));

        if (status == 0) {
            printf("Command executed successfully.\n");
        } else if (status == 127) {
            fprintf(stderr, "Command not found.\n");
        } else {
            fprintf(stderr, "Command failed with status %d.\n", status);
        }
    }

    return 0;
}