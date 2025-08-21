//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 64
#define DELIM " \n"

// Function to parse the command line input into arguments
void parse_input(char *input, char **args) {
    char *token;
    int index = 0;

    token = strtok(input, DELIM);
    while (token != NULL) {
        args[index++] = token;
        token = strtok(NULL, DELIM);
    }
    args[index] = NULL; // Null-terminate the arguments array
}

// Function to handle I/O redirection
void redirect_io(char **args, int *input_fd, int *output_fd) {
    for (int i = 0; args[i] != NULL; i++) {
        if (strcmp(args[i], "<") == 0) {
            *input_fd = open(args[i + 1], O_RDONLY);
            if (*input_fd < 0) {
                perror("Open input file failed");
                exit(1);
            }
            args[i] = NULL; // Remove the input redirection from the argument list
        }
        else if (strcmp(args[i], ">") == 0) {
            *output_fd = open(args[i + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (*output_fd < 0) {
                perror("Open output file failed");
                exit(1);
            }
            args[i] = NULL; // Remove the output redirection from the argument list
        }
    }
}

// Function to execute a command
void execute_command(char **args) {
    int input_fd = -1, output_fd = -1;

    // Handle I/O redirection if necessary
    redirect_io(args, &input_fd, &output_fd);

    pid_t pid = fork();
    if (pid == 0) { // Child process
        if (input_fd != -1) {
            dup2(input_fd, STDIN_FILENO);
            close(input_fd);
        }
        if (output_fd != -1) {
            dup2(output_fd, STDOUT_FILENO);
            close(output_fd);
        }
        execvp(args[0], args); // Execute the command
        perror("Command execution failed");
        exit(1);
    } else if (pid > 0) { // Parent process
        if (output_fd != -1) close(output_fd);
        if (input_fd != -1) close(input_fd);
    } else {
        perror("Fork failed");
    }
}

// Function to handle command piping
void execute_pipeline(char *input) {
    char *cmds[10]; // Array for commands separated by pipes
    char *args[MAX_ARGS];
    int pipefd[2], last_fd = -1;

    int cmd_count = 0;
    cmds[cmd_count] = strtok(input, "|");
    while (cmds[cmd_count] != NULL) {
        cmd_count++;
        cmds[cmd_count] = strtok(NULL, "|");
    }

    for (int i = 0; i < cmd_count; i++) {
        if (i < cmd_count - 1) {
            pipe(pipefd); // Create pipe
        }
        parse_input(cmds[i], args);
        
        if (fork() == 0) { // Child process
            if (last_fd != -1) { // If there's a previous pipe
                dup2(last_fd, STDIN_FILENO);
                close(last_fd);
            }
            if (i < cmd_count - 1) { // If not the last command
                dup2(pipefd[1], STDOUT_FILENO);
                close(pipefd[1]);
            }
            execvp(args[0], args);
            perror("Command execution failed");
            exit(1);
        } else { // Parent process
            if (last_fd != -1) close(last_fd);
            if (i < cmd_count - 1) {
                close(pipefd[1]);
                last_fd = pipefd[0]; // Save the read end of pipe
            }
        }
    }

    while (wait(NULL) > 0); // Wait for all child processes to finish
}

int main() {
    char input[MAX_CMD_LEN];

    while (1) {
        printf("myshell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue;
        }
        
        // Handle exit command
        if (strcmp(input, "exit\n") == 0) {
            break;
        }

        // Execute pipeline if detected
        if (strchr(input, '|')) {
            execute_pipeline(input);
        } else {
            char *args[MAX_ARGS];
            parse_input(input, args);
            execute_command(args);
        }
    }

    return 0;
}