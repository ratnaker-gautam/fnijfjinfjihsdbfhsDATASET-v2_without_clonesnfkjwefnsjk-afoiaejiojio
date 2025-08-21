//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10

char **split_command(char *command);
pid_t fork(void);
int execute_command(char **arguments);

int main(void) {
    char input[MAX_COMMAND_LENGTH];
    pid_t child_pid;

    printf("Surrealist Shell\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        child_pid = fork();

        if (child_pid == 0) {
            char **arguments = split_command(input);
            execute_command(arguments);
            exit(0);
        } else if (child_pid < 0) {
            perror("Fork error");
        } else {
            wait(NULL);
        }
    }

    return 0;
}

char **split_command(char *command) {
    int argc = 0;
    char **arguments = malloc(MAX_ARGUMENTS * sizeof(char*));
    char *token;

    token = strtok(command, " ");
    while (token!= NULL) {
        arguments[argc++] = token;
        token = strtok(NULL, " ");
    }
    arguments[argc] = NULL;

    return arguments;
}

pid_t fork(void) {
    pid_t pid;

    pid = fork();

    if (pid == -1) {
        perror("Fork error");
        exit(1);
    }

    return pid;
}

int execute_command(char **arguments) {
    pid_t pid;
    int status;

    if (arguments[0] == NULL) {
        return 1;
    }

    pid = fork();

    if (pid == 0) {
        if (execvp(arguments[0], arguments) == -1) {
            perror("Exec error");
            exit(1);
        }
    } else if (pid < 0) {
        perror("Fork error");
    } else {
        waitpid(pid, &status, 0);
    }

    return 0;
}