//Falcon-180B DATASET v1.0 Category: System administration ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *arguments[MAX_ARGUMENTS];
    int argument_count = 0;

    printf("Welcome to the Simple Shell!\n");

    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        // Remove newline character from input buffer
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        // Split input buffer into arguments
        char *token = strtok(input_buffer, DELIM);
        while (token!= NULL) {
            if (argument_count >= MAX_ARGUMENTS) {
                printf("Error: Too many arguments.\n");
                break;
            }
            arguments[argument_count++] = token;
            token = strtok(NULL, DELIM);
        }

        // Execute command
        pid_t pid = fork();
        if (pid == -1) {
            printf("Error: Fork failed.\n");
        } else if (pid == 0) {
            // Child process
            if (argument_count == 0) {
                printf("Error: No command specified.\n");
                exit(1);
            }
            if (strcmp(arguments[0], "exit") == 0) {
                exit(0);
            } else {
                execvp(arguments[0], arguments);
                perror("execvp");
                exit(1);
            }
        } else {
            // Parent process
            int status;
            waitpid(pid, &status, 0);
        }

        argument_count = 0;
    }

    return 0;
}