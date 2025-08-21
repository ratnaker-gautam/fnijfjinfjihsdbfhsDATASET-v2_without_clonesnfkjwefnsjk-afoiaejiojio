//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_COMMANDS 100
#define MAX_INPUT 1024
#define MAX_ARGS 100

void execute_command(char *input);
void parse_command(char *input, char **commands);
void execute_single_command(char **args);
int is_internal_command(char **args);
void change_directory(char **args);
void show_help();

int main() {
    char input[MAX_INPUT];
    char *commands[MAX_COMMANDS];

    printf("Welcome to MyShell! Type 'help' for a list of commands.\n");

    while (1) {
        printf("MyShell> ");
        if (!fgets(input, sizeof(input), stdin)) {
            break; // Exit on EOF
        }

        input[strcspn(input, "\n")] = 0; // Remove the trailing newline
        if (strcmp(input, "exit") == 0) {
            break; // Exit the shell
        }

        parse_command(input, commands);
        for (int i = 0; commands[i] != NULL; i++) {
            execute_command(commands[i]);
        }
    }

    return 0;
}

void parse_command(char *input, char **commands) {
    char *cmd = strtok(input, "|");
    int i = 0;

    while (cmd != NULL) {
        commands[i++] = cmd;
        cmd = strtok(NULL, "|");
    }
    commands[i] = NULL; // Null-terminate the commands array
}

void execute_command(char *input) {
    char *args[MAX_ARGS];
    char *arg = strtok(input, " ");
    int i = 0;

    while (arg != NULL) {
        args[i++] = arg;
        arg = strtok(NULL, " ");
    }
    args[i] = NULL; // Null-terminate the argument list

    if (is_internal_command(args)) {
        return; // Internal command executed, no need to continue
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("Failed to fork");
        return;
    } else if (pid == 0) {
        // Child process
        execute_single_command(args);
        exit(0); // Ensure child exits after command execution
    } else {
        // Parent process
        wait(NULL);
    }
}

int is_internal_command(char **args) {
    if (args[0] == NULL) {
        return 0; // No command
    }
    if (strcmp(args[0], "cd") == 0) {
        change_directory(args);
        return 1;
    }
    if (strcmp(args[0], "help") == 0) {
        show_help();
        return 1;
    }
    return 0; // Not an internal command
}

void change_directory(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "cd: missing argument\n");
    } else if (chdir(args[1]) != 0) {
        perror("cd failed");
    }
}

void show_help() {
    printf("MyShell Commands:\n");
    printf("1. cd [directory] - Change the current directory\n");
    printf("2. help - Show this help message\n");
    printf("3. exit - Exit the shell\n");
    printf("You can also use normal Unix commands and pipes! Example: ls -l | grep .c\n");
}

void execute_single_command(char **args) {
    // Check for redirection
    int input_fd = 0, output_fd = 1;

    for (int i = 0; args[i] != NULL; i++) {
        if (strcmp(args[i], ">") == 0) {
            output_fd = open(args[i + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (output_fd < 0) {
                perror("Error opening file for output redirection");
                exit(1);
            }
            args[i] = NULL; // Terminate args where redirection happens
        } else if (strcmp(args[i], "<") == 0) {
            input_fd = open(args[i + 1], O_RDONLY);
            if (input_fd < 0) {
                perror("Error opening file for input redirection");
                exit(1);
            }
            args[i] = NULL; // Terminate args where redirection happens
        }
    }

    if (dup2(input_fd, STDIN_FILENO) < 0) {
        perror("dup2 error for input");
        exit(1);
    }
    if (dup2(output_fd, STDOUT_FILENO) < 0) {
        perror("dup2 error for output");
        exit(1);
    }

    execvp(args[0], args);
    perror("Execution failed"); // If exec fails
}