//Falcon-180B DATASET v1.0 Category: System administration ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_ARGS 10

// Function to split command into arguments
void split_command(char *command, char **args) {
    int i = 0;
    char *token = strtok(command, " ");

    while (token!= NULL) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
}

// Function to execute a command
int execute_command(char **args) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            fprintf(stderr, "Error executing command: %s\n", args[0]);
            exit(1);
        }
    } else if (pid < 0) {
        // Fork failed
        fprintf(stderr, "Error forking process\n");
        exit(1);
    } else {
        // Parent process
        waitpid(pid, &status, 0);
    }

    return status;
}

// Function to handle signals
void handle_signal(int signal) {
    switch (signal) {
        case SIGINT:
            fprintf(stdout, "Exiting...\n");
            exit(0);
        default:
            fprintf(stderr, "Unknown signal received: %d\n", signal);
    }
}

// Main function
int main(int argc, char *argv[]) {
    char input[MAX_ARGS];
    char *args[MAX_ARGS];

    signal(SIGINT, handle_signal);

    while (1) {
        fprintf(stdout, "> ");
        fgets(input, MAX_ARGS, stdin);

        split_command(input, args);
        execute_command(args);
    }

    return 0;
}