//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_NUM_ARGS 100

void execute_command(char **args);
void change_directory(char **args);
void prompt_user();
void parse_command(char *command, char **args);
int is_builtin_command(char **args);

int main() {
    char command[MAX_COMMAND_LENGTH];
    char *args[MAX_NUM_ARGS];
    
    while (1) {
        prompt_user();
        if (fgets(command, MAX_COMMAND_LENGTH, stdin) == NULL) {
            perror("fgets");
            continue;
        }

        // Remove the trailing newline character from the command
        command[strcspn(command, "\n")] = 0;

        // Parse the command into arguments
        parse_command(command, args);

        // Check for empty command
        if (args[0] == NULL) {
            continue;
        }

        // Handle built-in commands
        if (is_builtin_command(args)) {
            continue;
        }

        // Execute the command
        execute_command(args);
    }
    
    return 0;
}

void prompt_user() {
    printf("shell> ");
}

void parse_command(char *command, char **args) {
    int i = 0;
    char *token;

    token = strtok(command, " ");
    while (token != NULL && i < MAX_NUM_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL; // Null-terminate the argument list
}

int is_builtin_command(char **args) {
    if (strcmp(args[0], "cd") == 0) {
        change_directory(args);
        return 1;
    }
    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    }
    return 0; // Not a built-in command
}

void change_directory(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "cd: missing argument\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("cd");
        }
    }
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    // Fork a child process
    pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("execvp");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        // Error forking
        perror("fork");
    } else {
        // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}