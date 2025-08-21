//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LINE 1024  /* Maximum length of input line */
#define MAX_ARGS 100   /* Maximum number of arguments */

void execute_command(char **args, int background) {
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } 
    
    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("Command execution failed");
            exit(1);
        }
    } else { // Parent process
        if (!background) {
            waitpid(pid, NULL, 0); // Wait for the child to finish if not a background job
        } else {
            printf("Started background process with PID: %d\n", pid);
        }
    }
}

void change_directory(char *path) {
    if (chdir(path) != 0) {
        perror("cd failed");
    }
}

int main() {
    char line[MAX_LINE];          // Input line
    char *args[MAX_ARGS];        // Command-line arguments
    char *token;                 // For parsing the input line
    char *delim = " \t\n";       // Token delimiters
    int background;              // Background process flag

    while (1) {
        printf("myshell> ");      // Prompt
        if (fgets(line, sizeof(line), stdin) == NULL) {
            perror("fgets failed");
            continue;
        }

        // Check if it's an empty command
        if (line[0] == '\n') {
            continue;
        }

        // Parse the input line
        int i = 0;
        background = 0;
        token = strtok(line, delim);
        
        while (token != NULL) {
            if (strcmp(token, "&") == 0) {
                background = 1;    // Set background flag
            } else {
                args[i++] = token; // Store argument
            }
            token = strtok(NULL, delim);
        }
        args[i] = NULL; // Null-terminate the argument list

        // Built-in command 'cd'
        if (args[0] != NULL && strcmp(args[0], "cd") == 0) {
            if (i > 1) {
                change_directory(args[1]);
            } else {
                change_directory(getenv("HOME"));
            }
        } 
        // Exit the shell
        else if (args[0] != NULL && strcmp(args[0], "exit") == 0) {
            exit(0);
        } 
        // Execute commands
        else if (args[0] != NULL) {
            execute_command(args, background);
        }
    }

    return 0;
}