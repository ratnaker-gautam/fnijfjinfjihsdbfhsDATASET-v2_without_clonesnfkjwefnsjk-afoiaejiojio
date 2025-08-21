//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_NUM_ARGS 100

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("shell");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("shell");
    } else {
        // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void parse_input(char *input, char **args) {
    while (*input) {
        while (*input == ' ') input++;

        if (*input == '\0') break;

        *args++ = input;

        while (*input && *input != ' ') input++;

        if (*input) {
            *input++ = '\0';
        }
    }
    *args = NULL;
}

int main() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_NUM_ARGS];

    printf("Welcome to Mini Shell! Type 'exit' to leave.\n");

    while (1) {
        printf("minishell> ");
        
        // Read user input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("fgets failed");
            continue;
        }
        
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting Mini Shell. Goodbye!\n");
            break;
        }

        // Parse the input into arguments
        parse_input(input, args);

        // Execute the command
        execute_command(args);
    }

    return 0;
}