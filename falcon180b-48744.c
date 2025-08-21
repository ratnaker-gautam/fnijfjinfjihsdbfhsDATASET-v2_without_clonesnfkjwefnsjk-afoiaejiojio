//Falcon-180B DATASET v1.0 Category: System administration ; Style: peaceful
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

int main(int argc, char *argv[]) {
    char *args[MAX_ARGS];
    int num_args = 0;
    char input_buffer[MAX_COMMAND_LENGTH];
    pid_t child_pid;
    int status;

    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        // Remove newline character from input buffer
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        // Split input buffer into arguments
        char *token = strtok(input_buffer, DELIM);
        while (token!= NULL) {
            args[num_args++] = token;
            token = strtok(NULL, DELIM);
            if (num_args >= MAX_ARGS) {
                printf("Too many arguments.\n");
                num_args = 0;
                break;
            }
        }

        // If no arguments were provided, continue to next iteration of loop
        if (num_args == 0) {
            continue;
        }

        // Fork a new process to execute the command
        child_pid = fork();

        if (child_pid == -1) {
            printf("Error forking process.\n");
        } else if (child_pid == 0) {
            // Child process
            execvp(args[0], args);
            // If execvp returns, an error occurred
            perror("execvp");
            exit(1);
        } else {
            // Parent process
            waitpid(child_pid, &status, 0);
        }

        num_args = 0;
    }

    return 0;
}