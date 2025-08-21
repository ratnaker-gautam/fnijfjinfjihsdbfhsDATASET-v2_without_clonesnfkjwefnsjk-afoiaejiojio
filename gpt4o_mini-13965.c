//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_NUM_ARGS 100

void execute_command(char **args);
void parse_input(char *input, char **args);
void sigchld_handler(int signo);
void init_shell();

int main() {
    init_shell(); // Initialize shell settings

    char input[MAX_INPUT_SIZE];
    char *args[MAX_NUM_ARGS];
    
    while (1) {
        printf("myshell> "); // Display shell prompt
        if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
            printf("\nExiting myshell...\n");
            break;
        }
        
        // Remove trailing newline character from input
        input[strcspn(input, "\n")] = 0;

        // Ignore empty commands
        if (strlen(input) == 0) {
            continue;
        }
        
        parse_input(input, args); // Parse the input string
        
        if (strcmp(args[0], "exit") == 0) { // Check for exit command
            printf("Exiting myshell...\n");
            break;
        }
        
        execute_command(args); // Execute the command
    }
    return 0;
}

void init_shell() {
    signal(SIGCHLD, sigchld_handler); // Handle zombie processes
    printf("Welcome to myshell! Type 'exit' to leave.\n");
}

void sigchld_handler(int signo) {
    while (waitpid(-1, NULL, WNOHANG) > 0); // Reap zombie processes
}

void parse_input(char *input, char **args) {
    char *token;
    int position = 0;

    token = strtok(input, " ");
    while (token != NULL) {
        args[position++] = token; // Store each token in args array
        if (position >= MAX_NUM_ARGS) {
            break; // Prevent buffer overflow
        }
        token = strtok(NULL, " ");
    }
    args[position] = NULL; // Null-terminate the arguments
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork(); // Fork a new process
    if (pid == -1) {
        perror("fork"); // Error occurred
        return;
    }
    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) { // Execute command
            perror("exec"); // Error executing command
        }
        exit(EXIT_FAILURE); // Exit child process
    } else { // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED); // Wait for child process
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}