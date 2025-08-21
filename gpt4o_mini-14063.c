//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_SIZE 1024
#define MAX_NUM_ARGS 100

void execute_command(char **args) {
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) < 0) {
            perror("Command execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void change_directory(char *path) {
    if (chdir(path) != 0) {
        perror("cd failed");
    }
}

void parse_command(char *cmd, char **args) {
    char *arg = strtok(cmd, " \n");
    int index = 0;
    while (arg != NULL) {
        args[index++] = arg;
        arg = strtok(NULL, " \n");
    }
    args[index] = NULL; // Null-terminate the args
}

int main() {
    char cmd[MAX_CMD_SIZE];
    char *args[MAX_NUM_ARGS];

    while (1) {
        printf("myshell> ");
        if (fgets(cmd, sizeof(cmd), stdin) == NULL) {
            perror("Failed to read command");
            continue;
        }

        // Check for exit command
        if (strncmp(cmd, "exit", 4) == 0) {
            break;
        }

        // Check for change directory command
        if (strncmp(cmd, "cd", 2) == 0) {
            char *path = strtok(cmd + 2, " ");
            if (path != NULL) {
                change_directory(path);
            } else {
                // If no path is provided, go to home directory
                chdir(getenv("HOME"));
            }
            continue;
        }

        // Parse and execute the command
        parse_command(cmd, args);
        execute_command(args);
    }

    return 0;
}