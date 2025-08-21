//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 100

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork(); // Create a child process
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
    int pos = 0;
    char *token = strtok(input, " \n");
    while (token != NULL) {
        args[pos++] = token;
        token = strtok(NULL, " \n");
    }
    args[pos] = NULL; // Null terminate the args array
}

int main() {
    char input[MAX_CMD_LEN];
    char *args[MAX_ARGS];

    printf("Welcome to My Shell! Type 'exit' to quit.\n");

    while (1) {
        printf("> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Exit on error or EOF
        }

        // If the input is 'exit', terminate the shell
        if (strcmp(input, "exit\n") == 0) {
            printf("Exiting the shell. Goodbye!\n");
            break;
        }

        parse_input(input, args); // Parse input into arguments
        if (args[0] != NULL) { // Ensure there is a command to execute
            execute_command(args);
        }
    }

    return 0;
}