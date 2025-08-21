//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: future-proof
#define _POSIX_C_SOURCE 200809L  // Future-proof C standard
#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

// Maximum command length
#define MAX_COMMAND_LENGTH 1024

// Maximum number of arguments
#define MAX_ARGS 32

// Maximum number of pipes
#define MAX_PIPES 16

// Shell prompt
#define PS1 "myshell$ "

// Built-in commands
enum builtins {
    CD,  // Change directory
    EXIT  // Exit the shell
};

// Command structure
struct command {
    char *argv[MAX_ARGS + 1];  // Argument list
    int argc;                   // Number of arguments
    int pipes[2][2];            // Pipe descriptors
    pid_t pid;                  // Process ID
    int status;                 // Exit status
};

// List of built-in commands
const char *builtins[] = {"cd", "exit", NULL};

// Create a new command
struct command *command_new() {
    struct command *cmd = malloc(sizeof(struct command));
    if (!cmd) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    memset(cmd, 0, sizeof(struct command));
    return cmd;
}

// Free a command
void command_free(struct command *cmd) {
    if (cmd) {
        for (int i = 0; i < cmd->argc; i++) {
            free(cmd->argv[i]);
        }
        free(cmd);
    }
}

// Parse a command line
struct command *command_parse(const char *line) {
    struct command *cmd = command_new();

    char *token;
    int i = 0;
    while ((token = strtok(line, " \t\n")) != NULL && i < MAX_ARGS) {
        cmd->argv[i++] = strdup(token);
        line = NULL;
    }
    cmd->argv[i] = NULL;
    cmd->argc = i;

    return cmd;
}

// Execute a command
int command_execute(struct command *cmd) {
    if (cmd->argc == 0) {
        return 0;
    }

    // Check for built-in commands
    for (int i = 0; builtins[i]; i++) {
        if (strcmp(cmd->argv[0], builtins[i]) == 0) {
            switch (i) {
                case CD:
                    if (cmd->argc < 2) {
                        fprintf(stderr, "cd: missing operand\n");
                        return 1;
                    }
                    if (chdir(cmd->argv[1]) < 0) {
                        perror("chdir");
                        return 1;
                    }
                    return 0;
                case EXIT:
                    exit(EXIT_SUCCESS);
            }
        }
    }

    // Create a pipe
    if (pipe2(cmd->pipes[0], O_CLOEXEC) < 0) {
        perror("pipe2");
        return 1;
    }

    // Fork a new process
    cmd->pid = fork();
    if (cmd->pid < 0) {
        perror("fork");
        return 1;
    }

    if (cmd->pid == 0) {  // Child process
        // Redirect stdin and stdout to the pipe
        dup2(cmd->pipes[0][1], STDOUT_FILENO);
        dup2(cmd->pipes[1][0], STDIN_FILENO);

        // Close the unused pipe ends
        close(cmd->pipes[0][0]);
        close(cmd->pipes[1][1]);

        // Execute the command
        if (execvp(cmd->argv[0], cmd->argv) < 0) {
            perror("execvp");
            exit(EXIT_FAILURE);
        }
    } else {  // Parent process
        // Close the unused pipe ends
        close(cmd->pipes[0][1]);
        close(cmd->pipes[1][0]);
    }

    return 0;
}

// Wait for all commands to finish
void command_wait(struct command *cmd) {
    int status;
    while (waitpid(cmd->pid, &status, 0) == -1) {
        if (errno != EINTR) {
            perror("waitpid");
            exit(EXIT_FAILURE);
        }
    }
    cmd->status = WEXITSTATUS(status);
}

// Print the command prompt
void prompt() { printf(PS1); }

// Main loop
int main(void) {
    char line[MAX_COMMAND_LENGTH];

    while (1) {
        prompt();
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }

        struct command *cmd = command_parse(line);
        if (cmd->argc > 0) {
            command_execute(cmd);
            command_wait(cmd);
        }
        command_free(cmd);
    }

    return EXIT_SUCCESS;
}