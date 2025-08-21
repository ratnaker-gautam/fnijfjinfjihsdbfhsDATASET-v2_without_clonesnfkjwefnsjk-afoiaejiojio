//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

char **split_command(char *command);
int execute_command(char **arguments);

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    char **arguments;
    pid_t pid;
    int status;

    printf("Enter commands. Type 'exit' to quit.\n");

    while (1) {
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);
        if (strcmp(input_buffer, "exit\n") == 0) {
            break;
        }

        arguments = split_command(input_buffer);
        if (arguments == NULL) {
            printf("Invalid command.\n");
            continue;
        }

        pid = fork();
        if (pid == -1) {
            printf("Fork failed.\n");
            exit(1);
        } else if (pid > 0) {
            waitpid(pid, &status, 0);
        } else {
            execute_command(arguments);
            exit(0);
        }
    }

    return 0;
}

char **split_command(char *command) {
    int argc = 0;
    char **arguments = NULL;
    char *token;

    token = strtok(command, DELIM);
    while (token!= NULL) {
        argc++;
        arguments = realloc(arguments, sizeof(char *) * argc);
        arguments[argc - 1] = token;
        token = strtok(NULL, DELIM);
    }

    return arguments;
}

int execute_command(char **arguments) {
    pid_t pid;
    int status;

    if (arguments[0] == NULL) {
        printf("Command not found.\n");
        return 1;
    }

    pid = fork();
    if (pid == -1) {
        printf("Fork failed.\n");
        exit(1);
    } else if (pid > 0) {
        waitpid(pid, &status, 0);
    } else {
        execvp(arguments[0], arguments);
        exit(1);
    }

    return 0;
}