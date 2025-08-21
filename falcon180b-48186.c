//Falcon-180B DATASET v1.0 Category: System administration ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 80
#define MAX_ARGS 10

// Function to split a string into an array of strings
void split_string(char *str, char **args, int max_args) {
    int i = 0;
    char *token = strtok(str, " ");
    while (token!= NULL && i < max_args) {
        args[i] = token;
        i++;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGS];
    pid_t pid;
    int status;

    // Prompt the user for a command
    printf("Enter a command: ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    // Split the input string into an array of arguments
    split_string(input, args, MAX_ARGS);

    // Execute the command
    pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("execvp");
            exit(1);
        }
    } else if (pid < 0) {
        // Error forking
        perror("fork");
        exit(1);
    } else {
        // Parent process
        waitpid(pid, &status, 0);
    }

    return 0;
}