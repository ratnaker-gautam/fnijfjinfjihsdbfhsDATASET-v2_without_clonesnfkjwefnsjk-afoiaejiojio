//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_SIZE 1024
#define MAX_ARG_SIZE 100

void execute_command(char **args);
void change_directory(char *path);
void parse_command(char *command, char **args);
void clear_buffer(char *buffer, size_t size);

int main() {
    char command[MAX_CMD_SIZE];
    char *args[MAX_ARG_SIZE];

    while (1) {
        printf("myshell> "); // Prompt for input
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("fgets failed");
            continue;
        }

        // Remove trailing newline character
        command[strcspn(command, "\n")] = 0;

        // Check for empty command
        if (strlen(command) == 0) {
            continue;
        }

        // Parse command into arguments
        parse_command(command, args);

        // Handle built-in command
        if (args[0] == NULL) {
            continue;
        } else if (strcmp(args[0], "exit") == 0) {
            break; // Exit the shell
        } else if (strcmp(args[0], "cd") == 0) {
            change_directory(args[1]);
            continue;
        }

        // Execute external command
        execute_command(args);
    }

    return 0;
}

void execute_command(char **args) {
    pid_t pid = fork(); // Create a new process

    if (pid < 0) {
        perror("Fork failed");
        return;
    }

    if (pid == 0) {
        // In child process
        if (execvp(args[0], args) < 0) {
            perror("Command execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // In parent process
        wait(NULL); // Wait for child process to finish
    }
}

void change_directory(char *path) {
    if (path == NULL) {
        fprintf(stderr, "cd: missing argument\n");
        return;
    }

    if (chdir(path) != 0) {
        perror("cd failed");
    }
}

void parse_command(char *command, char **args) {
    char *token;
    int index = 0;

    token = strtok(command, " ");
    while (token != NULL && index < MAX_ARG_SIZE - 1) {
        args[index++] = token;
        token = strtok(NULL, " ");
    }
    args[index] = NULL; // Null-terminate the argument list
}

void clear_buffer(char *buffer, size_t size) {
    memset(buffer, 0, size);
}