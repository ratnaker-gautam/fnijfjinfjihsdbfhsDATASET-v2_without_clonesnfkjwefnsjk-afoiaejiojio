//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: calm
// A basic Unix-like shell example program in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LINE 80
#define MAX_ARGS 20

int main(int argc, char *argv[]) {
    char *args[MAX_ARGS];
    char line[MAX_LINE];
    char *command;
    char *arguments;
    int num_args;
    int i;

    // Initialize variables
    args[0] = NULL;
    num_args = 0;

    // Read and parse input
    while (1) {
        printf("$ ");
        fgets(line, MAX_LINE, stdin);
        command = strtok(line, " ");
        arguments = strtok(NULL, " ");
        if (command == NULL) {
            break;
        }
        args[num_args] = command;
        num_args++;
        if (arguments != NULL) {
            args[num_args] = arguments;
            num_args++;
        }
    }

    // Print input
    printf("Command: ");
    for (i = 0; i < num_args; i++) {
        printf("%s ", args[i]);
    }
    printf("\n");

    // Execute command
    if (num_args > 0) {
        execvp(args[0], args);
        perror("execvp");
    }

    return 0;
}