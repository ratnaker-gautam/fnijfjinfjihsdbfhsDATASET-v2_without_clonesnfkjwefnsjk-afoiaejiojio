//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARGS 100

void print_prompt() {
    printf("MyShell> ");
}

void execute_command(char *input) {
    char *args[MAX_ARGS];
    char *token;
    int arg_count = 0;

    // Tokenize the input command
    token = strtok(input, " \n");
    while (token != NULL && arg_count < MAX_ARGS - 1) {
        args[arg_count++] = token;
        token = strtok(NULL, " \n");
    }
    args[arg_count] = NULL;  // Null-terminate the argument list

    if (arg_count == 0) return;  // Empty command

    // Check for built-in commands
    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(args[0], "cd") == 0) {
        if (arg_count > 1) {
            if (chdir(args[1]) != 0) {
                perror("cd failed");
            }
        } else {
            fprintf(stderr, "cd: missing argument\n");
        }
        return;
    }

    // Fork and execute the command
    pid_t pid = fork();
    if (pid == -1) {
        perror("Failed to fork");
        return;
    }
    
    if (pid == 0) {  // Child process
        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
        }
        exit(EXIT_FAILURE);  // In case execvp returns
    } else {  // Parent process
        wait(NULL);  // Wait for child to finish
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    while (1) {
        print_prompt();
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;  // Error or EOF
        }
        
        execute_command(input);
    }

    return 0;
}