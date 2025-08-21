//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_NUM_ARGS 100

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork();
    
    if (pid == -1) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // In child process
        if (execvp(args[0], args) == -1) {
            perror("Error executing command");
            exit(EXIT_FAILURE);
        }
    } else {
        // In parent process
        do {
            wpid = waitpid(pid, &status, WNOHANG);
            if (wpid == -1) {
                perror("Wait failed");
                exit(EXIT_FAILURE);
            }
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void parse_command(char *cmd, char **args) {
    char *token;
    int index = 0;

    token = strtok(cmd, " \n");
    while (token != NULL && index < MAX_NUM_ARGS - 1) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL; // terminate the args array with NULL
}

int main() {
    char cmd[MAX_CMD_LENGTH];
    char *args[MAX_NUM_ARGS];

    printf("Welcome to MyShell! Type 'exit' to quit.\n");
    
    while (1) {
        printf("MyShell> ");
        
        // Get the command input
        if (!fgets(cmd, sizeof(cmd), stdin)) {
            perror("Failed to read command");
            continue;
        }

        // Exit if user types 'exit'
        if (strncmp(cmd, "exit", 4) == 0) {
            break;
        }

        // Parse and execute the command
        parse_command(cmd, args);
        if (args[0] != NULL) {
            execute_command(args);
        }
    }
    
    printf("Thank you for using MyShell. Goodbye!\n");
    return 0;
}