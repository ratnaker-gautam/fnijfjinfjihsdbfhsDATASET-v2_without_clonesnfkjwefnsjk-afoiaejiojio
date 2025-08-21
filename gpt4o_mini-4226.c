//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARG_LEN 100

void execute_command(char **args);
void parse_and_execute(char *input);
void handle_pipe(char *cmd1, char *cmd2);
void prompt();

int main() {
    char input[MAX_CMD_LEN];

    while (1) {
        prompt();  // Display a prompt
        if (fgets(input, sizeof(input), stdin) == NULL) {  // Get user input
            printf("\nExiting shell...\n");
            break;  // Exit on EOF
        }
        input[strcspn(input, "\n")] = 0;  // Remove newline character
        parse_and_execute(input);  // Parse and execute the command
    }

    return 0;
}

void prompt() {
    printf("MiniShell> ");  // Simple shell prompt
}

void parse_and_execute(char *input) {
    char *cmd1 = strtok(input, "|");  // Split command by pipe
    if (cmd1 != NULL) {
        char *cmd2 = strtok(NULL, "|");  // Get second part if exists
        if (cmd2) {
            handle_pipe(cmd1, cmd2);  // Handle piping between commands
        } else {
            char *args[MAX_ARG_LEN];
            int i = 0;

            // Tokenize the command into arguments
            char *token = strtok(cmd1, " ");
            while (token != NULL && i < MAX_ARG_LEN - 1) {
                args[i++] = token;
                token = strtok(NULL, " ");
            }
            args[i] = NULL;  // Null-terminate the argument list
            execute_command(args);  // Execute the command
        }
    }
}

void handle_pipe(char *cmd1, char *cmd2) {
    int fd[2];
    pid_t pid1, pid2;

    pipe(fd);  // Create a pipe

    if ((pid1 = fork()) == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid1 == 0) {  // First child process
        dup2(fd[1], STDOUT_FILENO);  // Redirect stdout to pipe write end
        close(fd[0]);  // Close unused read end
        close(fd[1]);
        
        char *args1[MAX_ARG_LEN];
        int i = 0;
        char *token = strtok(cmd1, " ");
        while (token != NULL && i < MAX_ARG_LEN - 1) {
            args1[i++] = token;
            token = strtok(NULL, " ");
        }
        args1[i] = NULL;  // Null-terminate

        execvp(args1[0], args1);  // Execute first command
        perror("execvp");  // If exec fails
        exit(EXIT_FAILURE);
    }

    if ((pid2 = fork()) == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid2 == 0) {  // Second child process
        dup2(fd[0], STDIN_FILENO);  // Redirect stdin to pipe read end
        close(fd[1]);  // Close unused write end
        close(fd[0]);

        char *args2[MAX_ARG_LEN];
        int i = 0;
        char *token = strtok(cmd2, " ");
        while (token != NULL && i < MAX_ARG_LEN - 1) {
            args2[i++] = token;
            token = strtok(NULL, " ");
        }
        args2[i] = NULL;  // Null-terminate

        execvp(args2[0], args2);  // Execute second command
        perror("execvp");  // If exec fails
        exit(EXIT_FAILURE);
    }

    close(fd[0]);  // Parent closes both ends
    close(fd[1]);

    waitpid(pid1, NULL, 0);  // Wait for first child
    waitpid(pid2, NULL, 0);  // Wait for second child
}

void execute_command(char **args) {
    pid_t pid = fork();  // Create a new process

    if (pid == -1) {
        perror("fork");  // Fork failed
        return;
    }

    if (pid == 0) {  // Child process
        if (execvp(args[0], args) == -1) {  // Execute command
            perror("execvp");
        }
        exit(EXIT_FAILURE); // Exit on failure
    } else {
        wait(NULL);  // Parent process waits for child to complete
    }
}