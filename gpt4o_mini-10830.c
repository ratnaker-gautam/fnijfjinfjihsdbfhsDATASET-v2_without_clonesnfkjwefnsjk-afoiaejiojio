//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_COMMANDS 1024
#define MAX_LENGTH 1024

void execute_command(char *command) {
    char *args[MAX_COMMANDS];
    char *token = strtok(command, " \n");
    int i = 0;

    while (token != NULL && i < MAX_COMMANDS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL;

    pid_t pid = fork();

    if (pid == -1) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        execvp(args[0], args);
        perror("Execution failed"); // exec only returns on error
        exit(EXIT_FAILURE);
    } else {
        int status;
        waitpid(pid, &status, 0);
    }
}

int main() {
    char command[MAX_LENGTH];

    printf("Welcome to MyShell! Type 'exit' to quit.\n");

    while (1) {
        printf("myshell> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            if (feof(stdin)) {
                break; // Exit on EOF (Ctrl+D)
            }
            perror("fgets failed");
            continue;
        }

        if (strcmp(command, "exit\n") == 0) {
            break; // Exit the shell
        }

        execute_command(command);
    }

    printf("Exiting MyShell. Goodbye!\n");
    return 0;
}