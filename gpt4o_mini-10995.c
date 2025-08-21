//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <fcntl.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_ARGS 20

void executeCommand(char **args);
void cdCommand(char **args);
void redirectIO(char **args, int *in, int *out);
void parseAndExecute(char *input);

int main() {
    char input[MAX_CMD_LENGTH];

    while (1) {
        printf("shocked-shell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Exit on EOF
        }

        // Remove trailing newline
        input[strcspn(input, "\n")] = 0;

        // Process the command
        parseAndExecute(input);
    }

    return 0;
}

void parseAndExecute(char *input) {
    char *args[MAX_ARGS];
    char *token;
    int i = 0;

    // Split the input into arguments
    token = strtok(input, " ");
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL; // Null terminate the arguments

    // Handle built-in commands
    if (i == 0) return; // No command entered
    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(args[0], "cd") == 0) {
        cdCommand(args);
        return;
    }

    // Prepare for IO redirection
    int in = STDIN_FILENO, out = STDOUT_FILENO;
    redirectIO(args, &in, &out);

    // Fork a child process to execute commands
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        return;
    } else if (pid > 0) {
        // Parent process
        waitpid(pid, NULL, 0);
    } else {
        // Child process
        if (in != STDIN_FILENO) {
            dup2(in, STDIN_FILENO);
            close(in);
        }
        if (out != STDOUT_FILENO) {
            dup2(out, STDOUT_FILENO);
            close(out);
        }

        // Execute command
        execvp(args[0], args);
        perror("Command execution failed");
        exit(EXIT_FAILURE); // Exit child process on failure
    }
}

void executeCommand(char **args) {
    if (execvp(args[0], args) == -1) {
        perror("Execution failed");
    }
}

void cdCommand(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "shocked-shell: cd: missing argument\n");
        return;
    }
    if (chdir(args[1]) != 0) {
        perror("shocked-shell: cd: error changing directory");
    }
}

void redirectIO(char **args, int *in, int *out) {
    for (int i = 0; args[i] != NULL; i++) {
        // Check for output redirection
        if (strcmp(args[i], ">") == 0) {
            // Redirect output
            *out = open(args[i + 1], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
            if (*out < 0) {
                perror("shocked-shell: output redirection failed");
                *out = STDOUT_FILENO; // Reset to default
            }
            args[i] = NULL; // Remove redirection operator
            break;
        }

        // Check for input redirection
        if (strcmp(args[i], "<") == 0) {
            // Redirect input
            *in = open(args[i + 1], O_RDONLY);
            if (*in < 0) {
                perror("shocked-shell: input redirection failed");
                *in = STDIN_FILENO; // Reset to default
            }
            args[i] = NULL; // Remove redirection operator
            break;
        }
    }
}