//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 100

void handle_signal(int sig) {
    if (sig == SIGINT) {
        printf("\n");
    }
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    // Fork a child process to execute the command
    if ((pid = fork()) == 0) {
        // In child process
        if (execvp(args[0], args) == -1) {
            perror("shell");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("shell");
    } else {
        // In parent process, wait for the child process to finish
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void parse_and_execute(char *input) {
    char *args[MAX_ARGS];
    char *token;
    int i = 0;

    // Tokenize the input command
    token = strtok(input, " \n");
    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL;  // NULL-terminate the argument list

    // Check for built-in command
    if (i == 0) {
        return; // Empty input
    } else if (strcmp(args[0], "exit") == 0) {
        exit(EXIT_SUCCESS);
    }

    // Execute the command
    execute_command(args);
}

int main() {
    char input[MAX_CMD_LEN];

    // Setup signal handler for Ctrl+C
    signal(SIGINT, handle_signal);

    printf("Welcome to the simple shell! Type 'exit' to quit.\n");

    while (1) {
        printf("shell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        parse_and_execute(input);
    }

    return 0;
}