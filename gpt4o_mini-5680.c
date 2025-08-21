//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARGS 100

void execute_command(char **args);
void parse_input(char *input, char **args);
void change_directory(char **args);
void display_help();

int main() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARGS];

    while (1) {
        // Display a prompt
        printf("myshell> ");
        
        // Read the input command
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("fgets");
            continue;
        }

        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        // Parse the input into arguments
        parse_input(input, args);

        // Check for built-in commands
        if (args[0] == NULL) {
            continue; // Empty command
        }
        
        if (strcmp(args[0], "exit") == 0) {
            exit(0);
        } else if (strcmp(args[0], "cd") == 0) {
            change_directory(args);
            continue;
        } else if (strcmp(args[0], "help") == 0) {
            display_help();
            continue;
        }

        // Execute the command
        execute_command(args);
    }

    return 0;
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    // Create a child process
    if ((pid = fork()) == -1) {
        perror("fork");
        return;
    }

    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("execvp");
        }
        exit(EXIT_FAILURE);
    } else { // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void parse_input(char *input, char **args) {
    char *token;
    int index = 0;

    // Split input string by whitespace
    token = strtok(input, " ");
    while (token != NULL && index < MAX_ARGS - 1) {
        args[index++] = token;
        token = strtok(NULL, " ");
    }
    args[index] = NULL; // Null-terminate the argument list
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

void display_help() {
    printf("Simple Shell Help:\n");
    printf("Commands supported:\n");
    printf("  cd <directory>   Change the current directory\n");
    printf("  exit             Exit the shell\n");
    printf("  help             Display this help message\n");
    printf("Any other command will be executed as a system command.\n");
}