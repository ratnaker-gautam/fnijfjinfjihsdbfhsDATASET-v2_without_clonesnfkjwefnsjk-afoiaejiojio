//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_CMD_LENGTH 1024
#define MAX_NUM_ARGS 100

void execute_command(char **args);
void parse_command(char *input, char **args);
void handle_redirection(char **args, int *input_fd, int *output_fd);

int main() {
    char input[MAX_CMD_LENGTH];
    char *args[MAX_NUM_ARGS];
    int status;

    while (1) {
        printf("myshell> "); // Shell prompt
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("fgets failed");
            continue;
        }

        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        // Parse command
        parse_command(input, args);

        // Check for exit condition
        if (args[0] == NULL) {
            continue; // empty command
        } else if (strcmp(args[0], "exit") == 0) {
            printf("Exiting shell...\n");
            break;
        }

        // Execute command
        execute_command(args);
    }

    return 0;
}

void parse_command(char *input, char **args) {
    char *token;
    int index = 0;

    token = strtok(input, " ");
    while (token != NULL && index < MAX_NUM_ARGS - 1) {
        args[index++] = token;
        token = strtok(NULL, " ");
    }
    args[index] = NULL; // Null-terminate the array
}

void handle_redirection(char **args, int *input_fd, int *output_fd) {
    for (int i = 0; args[i] != NULL; i++) {
        // Input redirection
        if (strcmp(args[i], "<") == 0) {
            *input_fd = open(args[i + 1], O_RDONLY);
            if (*input_fd < 0) {
                perror("open for input redirection failed");
                exit(EXIT_FAILURE);
            }
            args[i] = NULL; // Split the args
            break;
        }

        // Output redirection
        if (strcmp(args[i], ">") == 0) {
            *output_fd = open(args[i + 1], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
            if (*output_fd < 0) {
                perror("open for output redirection failed");
                exit(EXIT_FAILURE);
            }
            args[i] = NULL; // Split the args
            break;
        }
    }
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;
    int input_fd = -1, output_fd = -1;

    handle_redirection(args, &input_fd, &output_fd);

    pid = fork(); // Create a child process
    if (pid == 0) {
        // In child process

        // Handle input redirection
        if (input_fd != -1) {
            dup2(input_fd, STDIN_FILENO);
            close(input_fd);
        }

        // Handle output redirection
        if (output_fd != -1) {
            dup2(output_fd, STDOUT_FILENO);
            close(output_fd);
        }

        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
            exit(EXIT_FAILURE); // Exit child process if exec failed
        }
    } else if (pid < 0) {
        perror("Fork failed");
    } else {
        // In parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }

    // Close file descriptors if they were opened
    if (input_fd != -1) close(input_fd);
    if (output_fd != -1) close(output_fd);
}