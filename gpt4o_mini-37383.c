//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024  // Maximum length of command
#define MAX_ARG_LEN 100   // Maximum number of arguments
#define MAX_ARGS 10

// Function prototypes
void execute_command(char *cmd);
void parse_input(char *input, char **args);
void print_prompt();

int main() {
    char input[MAX_CMD_LEN];
    char *args[MAX_ARGS];

    while (1) {
        print_prompt();
        
        // Read command from the user
        if (fgets(input, MAX_CMD_LEN, stdin) == NULL) {
            perror("fgets failed");
            continue;
        }

        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        // Check if the command is empty
        if (strlen(input) == 0) {
            continue;
        }

        // Parse and execute the command
        parse_input(input, args);
        execute_command(input);
    }

    return 0;
}

// Function to print the shell prompt
void print_prompt() {
    printf("myshell> ");
    fflush(stdout);
}

// Function to parse the input into arguments
void parse_input(char *input, char **args) {
    int i = 0;
    args[i] = strtok(input, " ");
    
    while (args[i] != NULL && i < MAX_ARGS - 1) {
        i++;
        args[i] = strtok(NULL, " ");
    }
    args[i] = NULL;  // Null-terminate the arguments array
}

// Function to execute the command
void execute_command(char *cmd) {
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
    } else if (pid == 0) {
        // Child process
        char *args[MAX_ARGS];
        parse_input(cmd, args);
        
        if (execvp(args[0], args) < 0) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);  // Wait for the child process to finish
    }
}