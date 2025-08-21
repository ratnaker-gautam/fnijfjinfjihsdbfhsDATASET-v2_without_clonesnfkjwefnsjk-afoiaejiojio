//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_NUM_ARGS 100

void prompt_user() {
    printf("MyShell> ");
}

void parse_command(char *input, char **args) {
    char *token = strtok(input, " \n");
    int index = 0;

    while (token != NULL) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL; // NULL-terminate the array of arguments
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    if ((pid = fork()) == -1) {
        perror("fork");
        return;
    }

    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("exec");
        }
        exit(EXIT_FAILURE);
    } else { // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

int main() {
    char input[MAX_CMD_LENGTH];
    char *args[MAX_NUM_ARGS];

    while (1) {
        prompt_user(); // Prompt user for input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("fgets");
            continue;
        }

        // Check for exit command
        if (strncmp(input, "exit", 4) == 0) {
            break; // Exit the shell
        }

        parse_command(input, args); // Parse the command into arguments
        execute_command(args); // Execute the command
    }

    printf("Exiting MyShell. Goodbye!\n");
    return 0;
}