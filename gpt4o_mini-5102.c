//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 256
#define MAX_ARG_LEN 10

void print_prompt() {
    printf("mysh> ");
}

void execute_command(char *cmd) {
    char *args[MAX_ARG_LEN];
    char *token = strtok(cmd, " \n");
    int i = 0;
    
    while (token != NULL && i < MAX_ARG_LEN - 1) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    
    args[i] = NULL; // Null-terminate the array of arguments

    if (i == 0) {
        return; // No command entered
    }

    // Fork process
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
        }
        exit(EXIT_FAILURE);
    } else {
        // Parent process
        wait(NULL); // Wait for child process to finish
    }
}

void process_input(char *input) {
    if (strchr(input, '|')) {
        // Handle piping (basic implementation)
        char *cmd1 = strtok(input, "|");
        char *cmd2 = strtok(NULL, "|");
        
        if (cmd1 != NULL && cmd2 != NULL) {
            int pipefd[2];
            if (pipe(pipefd) == -1) {
                perror("Pipe failed");
                return;
            }

            pid_t pid1 = fork();
            if (pid1 == 0) {
                // First child process
                dup2(pipefd[1], STDOUT_FILENO);
                close(pipefd[0]);
                close(pipefd[1]);
                execute_command(cmd1);
                exit(EXIT_SUCCESS);
            }

            pid_t pid2 = fork();
            if (pid2 == 0) {
                // Second child process
                dup2(pipefd[0], STDIN_FILENO);
                close(pipefd[0]);
                close(pipefd[1]);
                execute_command(cmd2);
                exit(EXIT_SUCCESS);
            }

            // Close pipe
            close(pipefd[0]);
            close(pipefd[1]);
            wait(NULL); // Wait for first child
            wait(NULL); // Wait for second child
        }
    } else {
        // Execute single command
        execute_command(input);
    }
}

int main() {
    char input[MAX_CMD_LEN];

    while (1) {
        print_prompt(); // Show shell prompt
        if (fgets(input, MAX_CMD_LEN, stdin) == NULL) {
            perror("Input error");
            continue;
        }

        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting shell...\n");
            break;
        }

        process_input(input); // Process the command line input
    }

    return 0;
}