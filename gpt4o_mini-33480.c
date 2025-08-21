//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 100

void execute_command(char **args) {
    pid_t pid = fork();
    
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Error executing command");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("Fork failed");
    } else {
        // Parent process
        wait(NULL);
    }
}

void change_directory(char *path) {
    if (chdir(path) != 0) {
        perror("cd failed");
    }
}

void parse_and_execute(char *input) {
    char *args[MAX_ARGS];
    char *token = strtok(input, " \n");
    int index = 0;

    while (token != NULL) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL;

    // Check built-in commands
    if (index > 0) {
        if (strcmp(args[0], "exit") == 0) {
            exit(0);
        } else if (strcmp(args[0], "cd") == 0) {
            if (index > 1) {
                change_directory(args[1]);
            } else {
                fprintf(stderr, "cd: missing argument\n");
            }
        } else {
            execute_command(args);
        }
    }
}

int main() {
    char input[MAX_CMD_LEN];

    while (1) {
        printf("my_shell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Handle EOF
        }
      
        parse_and_execute(input);
    }

    return 0;
}