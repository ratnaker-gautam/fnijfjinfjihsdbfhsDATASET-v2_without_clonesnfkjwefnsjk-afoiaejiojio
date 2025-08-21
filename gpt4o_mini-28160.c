//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100
#define MAX_NUM_COMMANDS 10

void parse_input(char *input, char **commands, int *num_commands);
void execute_commands(char **commands, int num_commands);
void execute_single_command(char *command);
void handle_cd(char **args);
void handle_exit();
void handle_pipes(char **commands, int num_commands);

int main() {
    char input[MAX_INPUT_SIZE];
    char *commands[MAX_NUM_COMMANDS];
    int num_commands;

    printf("Welcome to FunShell! Type 'exit' to quit.\n");
    
    while (1) {
        printf("FunShell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("fgets error");
            continue;
        }

        // Remove trailing newline character from input
        input[strcspn(input, "\n")] = 0;

        // Check if input is empty
        if (strlen(input) == 0) {
            continue;
        }

        // Parse the input into commands
        parse_input(input, commands, &num_commands);

        if (strlen(commands[0]) == 0) {
            continue;
        }

        // Built-in command handling
        if (strcmp(commands[0], "cd") == 0) {
            handle_cd(commands);
            continue;
        } else if (strcmp(commands[0], "exit") == 0) {
            handle_exit();
            break;
        }

        // Execute commands
        execute_commands(commands, num_commands);
    }

    return 0;
}

void parse_input(char *input, char **commands, int *num_commands) {
    char *cmd = strtok(input, "|");
    *num_commands = 0;

    while (cmd != NULL) {
        commands[*num_commands] = strdup(cmd);
        (*num_commands)++;
        cmd = strtok(NULL, "|");
    }
}

void execute_commands(char **commands, int num_commands) {
    if (num_commands == 1) {
        execute_single_command(commands[0]);
    } else {
        handle_pipes(commands, num_commands);
    }
}

void execute_single_command(char *command) {
    char *args[MAX_ARG_SIZE];
    char *arg = strtok(command, " ");
    int i = 0;

    while (arg != NULL && i < MAX_ARG_SIZE - 1) {
        args[i++] = arg;
        arg = strtok(NULL, " ");
    }
    args[i] = NULL; // Null-terminate the args

    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("exec error");
        }
        exit(EXIT_FAILURE); // Terminate child process on failure
    } else if (pid > 0) {
        // Parent process
        wait(NULL); // Wait for child to complete
    } else {
        perror("fork error");
    }
}

void handle_cd(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "cd: expected argument\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("cd error");
        }
    }
}

void handle_exit() {
    printf("Exiting FunShell. Bye!\n");
    exit(0);
}

void handle_pipes(char **commands, int num_commands) {
    int pipefds[2 * (num_commands - 1)];
    
    // Create all necessary pipes
    for (int i = 0; i < num_commands - 1; i++) {
        if (pipe(pipefds + i * 2) == -1) {
            perror("pipe error");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < num_commands; i++) {
        char *args[MAX_ARG_SIZE];
        char *arg = strtok(commands[i], " ");
        int j = 0;

        while (arg != NULL && j < MAX_ARG_SIZE - 1) {
            args[j++] = arg;
            arg = strtok(NULL, " ");
        }
        args[j] = NULL; // Null-terminate the args

        pid_t pid = fork();
        if (pid == 0) { // Child process
            if (i != 0) { // If not the first command
                dup2(pipefds[(i - 1) * 2], 0); // Read from previous pipe
            }
            if (i != num_commands - 1) { // If not the last command
                dup2(pipefds[i * 2 + 1], 1); // Write to next pipe
            }

            // Close all pipe file descriptors
            for (int k = 0; k < 2 * (num_commands - 1); k++) {
                close(pipefds[k]);
            }

            if (execvp(args[0], args) == -1) {
                perror("exec error");
            }
            exit(EXIT_FAILURE); // Terminate child process on failure
        } else if (pid < 0) { // Fork error
            perror("fork error");
        }
    }

    // Close all pipe file descriptors
    for (int i = 0; i < 2 * (num_commands - 1); i++) {
        close(pipefds[i]);
    }

    // Wait for all child processes
    for (int i = 0; i < num_commands; i++) {
        wait(NULL);
    }
}