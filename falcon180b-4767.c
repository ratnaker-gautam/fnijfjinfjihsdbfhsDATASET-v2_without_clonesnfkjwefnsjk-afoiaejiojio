//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10

// Function prototypes
int execute_command(char **args);
char *get_next_token(char *command);
int is_builtin_command(char *command);

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *command;
    char **args;
    int status;
    
    printf("Welcome to the Excited Shell!\n");
    while(1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        command = strtok(input, "\n");
        
        // Check if the command is a built-in command
        if(is_builtin_command(command)) {
            status = execute_command(args);
        } else {
            args = calloc(MAX_ARGUMENTS, sizeof(char *));
            int argc = 0;
            char *argv[MAX_ARGUMENTS];
            
            // Parse the command and arguments
            while((command = get_next_token(command))!= NULL) {
                argv[argc++] = command;
            }
            
            // Fork a new process to execute the command
            pid_t pid = fork();
            if(pid == 0) {
                // Child process
                execvp(argv[0], argv);
            } else if(pid < 0) {
                // Error forking
                perror("fork");
            } else {
                // Parent process
                waitpid(pid, &status, 0);
            }
        }
    }
    
    return 0;
}

// Function to execute a built-in command
int execute_command(char **args) {
    if(strcmp(args[0], "exit") == 0) {
        return 0;
    } else {
        printf("Invalid command: %s\n", args[0]);
        return 1;
    }
}

// Function to get the next token in a command
char *get_next_token(char *command) {
    char *token;
    char *delimiter = " ";
    token = strtok(command, delimiter);
    return token;
}

// Function to check if a command is a built-in command
int is_builtin_command(char *command) {
    if(strcmp(command, "exit") == 0) {
        return 1;
    } else {
        return 0;
    }
}