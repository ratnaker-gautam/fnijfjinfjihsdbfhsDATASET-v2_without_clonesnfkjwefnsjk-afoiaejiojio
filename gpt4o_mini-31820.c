//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 10
#define MAX_CMD_LEN 1024

void execute_command(char **args);
void cd_command(char **args);
void help_command();
void parse_input(char *input, char **args);

int main() {
    char input[MAX_CMD_LEN];
    char *args[MAX_ARGS];
    
    while (1) {
        // Print command prompt
        printf("myshell> ");
        
        // Get input from user
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue;
        }

        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;

        // Parse input to arguments
        parse_input(input, args);

        // If no command entered, continue
        if (args[0] == NULL) {
            continue;
        }
        
        // Built-in commands
        if (strcmp(args[0], "exit") == 0) {
            break;
        } else if (strcmp(args[0], "cd") == 0) {
            cd_command(args);
            continue;
        } else if (strcmp(args[0], "help") == 0) {
            help_command();
            continue;
        }

        // Execute external command
        execute_command(args);
    }

    return 0;
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    if ((pid = fork()) == -1) {
        perror("Fork failed");
        return;
    }

    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Error executing command");
        }
        exit(EXIT_FAILURE);
    } else {
        // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void cd_command(char **args) {
    if (args[1] != NULL) {
        if (chdir(args[1]) != 0) {
            perror("cd command failed");
        }
    } else {
        fprintf(stderr, "cd: missing argument\n");
    }
}

void help_command() {
    printf("Built-in commands:\n");
    printf("  cd <directory>  - Change the current directory\n");
    printf("  exit            - Exit the shell\n");
    printf("  help            - Display this help message\n");
}

void parse_input(char *input, char **args) {
    int position = 0;
    char *token = strtok(input, " ");
    
    while (token != NULL && position < MAX_ARGS - 1) {
        args[position++] = token;
        token = strtok(NULL, " ");
    }
    args[position] = NULL; // Last argument should be NULL for execvp
}