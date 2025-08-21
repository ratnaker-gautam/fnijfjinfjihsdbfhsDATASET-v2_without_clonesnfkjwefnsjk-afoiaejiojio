//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARG_LEN 100
#define MAX_NUM_ARGS 10

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork(); // Fork a child process

    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("shell");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        // Error forking
        perror("shell");
    } else {
        // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void change_directory(char *path) {
    if (chdir(path) != 0) {
        perror("shell");
    }
}

void read_input(char *input) {
    if (fgets(input, MAX_CMD_LEN, stdin) == NULL) {
        perror("shell");
        exit(EXIT_FAILURE);
    }
    input[strcspn(input, "\n")] = 0; // Remove newline character
}

int parse_input(char *input, char **args) {
    int argc = 0;
    char *token = strtok(input, " ");

    while (token != NULL && argc < MAX_NUM_ARGS - 1) {
        args[argc++] = token;
        token = strtok(NULL, " ");
    }
    args[argc] = NULL;

    return argc;
}

int main() {
    char input[MAX_CMD_LEN];
    char *args[MAX_NUM_ARGS];

    printf("Welcome to MyLBash (My Little Bash) Shell!\n");

    while (1) {
        printf("MyLBash> "); // Prompt for the shell
        read_input(input);

        if (strcmp(input, "exit") == 0) {
            // Exit command
            printf("Exiting MyLBash. Goodbye!\n");
            break;
        }

        if (strncmp(input, "cd", 2) == 0) {
            // Handle change directory
            char *path = input + 3; // Move past the "cd " part
            change_directory(path);
            continue; // Skip further processing
        }

        // Parse command
        int argc = parse_input(input, args);
        if (argc == 0) {
            continue; // Ignore empty input
        }

        // Execute command
        execute_command(args);
    }

    return 0; // Normal termination
}