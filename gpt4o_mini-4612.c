//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_NUM_ARGS 10

void parse_command(char *cmd, char **args) {
    char *token = strtok(cmd, " \n");
    int i = 0;
    while (token != NULL && i < MAX_NUM_ARGS) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL; // Null-terminate the array of arguments
}

void execute_command(char **args) {
    pid_t pid = fork();
    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
        }
        exit(EXIT_FAILURE); // Exit child if exec fails
    } else if (pid < 0) { // Fork failed
        perror("Fork failed");
    } else { // Parent process
        int status;
        waitpid(pid, &status, 0); // Wait for child to finish
    }
}

void change_directory(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "cd: missing argument\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("cd failed");
        }
    }
}

int main() {
    char command[MAX_CMD_LENGTH];
    char *args[MAX_NUM_ARGS];
    
    while (1) {
        printf("my_shell> ");
        
        // Get command input
        if (fgets(command, sizeof(command), stdin) == NULL) {
            printf("\nExiting shell...\n");
            break; // Exit on EOF
        }
        
        // Parse command
        parse_command(command, args);
        
        // Handle "exit" command
        if (args[0] != NULL && strcmp(args[0], "exit") == 0) {
            printf("Exiting shell...\n");
            break;
        }

        // Handle "cd" command
        if (args[0] != NULL && strcmp(args[0], "cd") == 0) {
            change_directory(args);
            continue; // Skip execution for cd
        }

        // Execute any other command
        if (args[0] != NULL) {
            execute_command(args);
        }
    }

    return 0;
}