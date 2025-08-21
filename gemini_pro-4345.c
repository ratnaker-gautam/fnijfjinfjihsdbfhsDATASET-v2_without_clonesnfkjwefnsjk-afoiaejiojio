//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 32

int main() {
    char cmd[MAX_CMD_LEN];
    char *args[MAX_ARGS];
    int status;
    
    while (1) {
        printf("Shell~> ");
        fgets(cmd, MAX_CMD_LEN, stdin);
        
        // Parse the command line
        int argc = 0;
        char *token = strtok(cmd, " ");
        while (token != NULL) {
            args[argc] = token;
            argc++;
            token = strtok(NULL, " ");
        }
        
        // Check for empty command line
        if (argc == 0) {
            continue;
        }
        
        // Check for built-in commands
        if (strcmp(args[0], "exit") == 0) {
            exit(0);
        }
        
        // Fork a child process
        pid_t pid = fork();
        if (pid == 0) {
            // Child process
            execvp(args[0], args);
            perror("execvp");
            exit(1);
        } else if (pid > 0) {
            // Parent process
            wait(&status);
            printf("Process %d exited with status %d\n", pid, status);
        } else {
            // Error
            perror("fork");
        }
    }
    
    return 0;
}