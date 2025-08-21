//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_CMD_LEN 1024
#define MAX_NUM_ARGS 100

void execute_command(char **args) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // In child process
        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // In parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void sigint_handler(int signo) {
    printf("\nType 'exit' to leave the shell\n");
}

void parse_command(char *input, char **args) {
    char *token;
    int position = 0;

    token = strtok(input, " \n");
    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, " \n");
    }
    args[position] = NULL; // Last argument must be NULL for execvp
}

int main() {
    char input[MAX_CMD_LEN];
    char *args[MAX_NUM_ARGS];

    // Set up signal handler for SIGINT
    signal(SIGINT, sigint_handler);

    printf("Welcome to Alan Turing Shell (ATS)! Type 'exit' to quit.\n");

    while (1) {
        printf("ATS> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\n");
            continue;
        }

        // Ignore empty commands
        if (strcmp(input, "\n") == 0) continue;

        // Trim newline character from input
        input[strcspn(input, "\n")] = 0;

        // Exit the shell
        if (strcmp(input, "exit") == 0) {
            printf("Exiting Alan Turing Shell...\n");
            break;
        }

        parse_command(input, args);
        execute_command(args);
    }

    return 0;
}