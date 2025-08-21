//Falcon-180B DATASET v1.0 Category: System administration ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10

char *split_string(char *str, char delimiter) {
    char *token = strtok(str, delimiter);
    return token;
}

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *command = NULL;
    char *arguments[MAX_ARGUMENTS];
    int num_arguments = 0;
    pid_t child_pid;
    int status;

    printf("Welcome to the C System Administration Shell!\n");

    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        // Remove newline character
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        // Split input into command and arguments
        command = strtok(input_buffer, " ");
        if (command == NULL) {
            continue;
        }

        num_arguments = 0;
        while ((arguments[num_arguments] = split_string(NULL, " "))!= NULL) {
            num_arguments++;
        }

        // Fork a child process to execute the command
        child_pid = fork();

        if (child_pid == -1) {
            perror("fork");
        } else if (child_pid == 0) {
            // Child process
            if (execvp(command, arguments) == -1) {
                perror("execvp");
                exit(1);
            }
        } else {
            // Parent process
            waitpid(child_pid, &status, 0);
        }
    }

    return 0;
}