//Falcon-180B DATASET v1.0 Category: System administration ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 50
#define DELIM " \t\r\n\a"

char **arguments;
int num_arguments;
pid_t child_pid;

void sig_handler(int signum) {
    if (signum == SIGCHLD) {
        int status;
        waitpid(child_pid, &status, WNOHANG);
    }
}

int launch_shell() {
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        setsid();

        if (execve("/bin/bash", NULL, NULL) == -1) {
            perror("execve");
            return 1;
        }
    } else {
        return 0;
    }
}

int execute_command(char *command) {
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        char *token = strtok(command, DELIM);

        if (token == NULL) {
            fprintf(stderr, "Invalid command\n");
            return 1;
        }

        if (strcmp(token, "exit") == 0) {
            return 0;
        } else {
            int i = 0;

            while ((token = strtok(NULL, DELIM))!= NULL) {
                arguments[i++] = token;

                if (i >= MAX_ARGUMENTS) {
                    fprintf(stderr, "Too many arguments\n");
                    return 1;
                }
            }

            num_arguments = i;

            if (execvp(arguments[0], arguments) == -1) {
                perror("execvp");
                return 1;
            }
        }
    } else {
        waitpid(pid, NULL, WNOHANG);
    }

    return 0;
}

int main() {
    signal(SIGCHLD, sig_handler);

    char input[MAX_COMMAND_LENGTH];
    printf("Welcome to the shell\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char *command = strtok(input, "\n");

        if (command == NULL) {
            continue;
        }

        execute_command(command);
    }

    return 0;
}