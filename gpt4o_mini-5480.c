//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024   
#define MAX_NUM_ARGS 100      

void executeCommand(char **args) {
    if (args[0] == NULL) {
        return; // Empty command
    }

    // Built-in command: exit
    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    }

    // Built-in command: cd
    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "cd: missing argument\n");
        } else if (chdir(args[1]) != 0) {
            perror("cd failed");
        }
        return;
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid == 0) {  // Child process
        if (execvp(args[0], args) == -1) {
            perror("Command execution failed");
        }
        exit(EXIT_FAILURE);  // Exit child process if exec fails
    } else if (pid < 0) {  // Fork failed
        perror("Fork failed");
    } else {  // Parent process
        int status;
        waitpid(pid, &status, 0);  // Wait for child process to finish
    }
}

void parseInput(char *input, char **args) {
    char *token = strtok(input, " \n");
    int position = 0;

    while (token != NULL && position < MAX_NUM_ARGS - 1) {
        args[position++] = token;
        token = strtok(NULL, " \n");
    }
    args[position] = NULL;  // Null-terminate the arguments array
}

int main() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_NUM_ARGS];

    while (1) {
        printf("mysh> ");  // Prompt
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue;
        }

        parseInput(input, args);
        executeCommand(args);
    }

    return 0;
}