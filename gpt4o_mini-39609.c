//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 256
#define MAX_ARG_LEN 64
#define MAX_NUM_ARGS 16 

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;
    pid = fork();

    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Unexpected Error");
        }
        exit(EXIT_FAILURE); // Exit child on failure
    } else if (pid < 0) {
        // Error forking
        perror("Fork Failed");
    } else {
        // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void parse_command(char *cmd, char **args) {
    int idx = 0;
    char *token = strtok(cmd, " \n");
    while (token != NULL && idx < MAX_NUM_ARGS - 1) {
        args[idx++] = token;
        token = strtok(NULL, " \n");
    }
    args[idx] = NULL; // Null-terminate the array of arguments
}

void shell_loop() {
    char *cmd = malloc(MAX_CMD_LEN);
    char *args[MAX_NUM_ARGS];

    if (cmd == NULL) {
        perror("Unexpected Error");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("SurpriseShell> ");
        if (fgets(cmd, MAX_CMD_LEN, stdin) == NULL) {
            break; // Exit on Ctrl+D
        }

        // Parse command
        parse_command(cmd, args);

        // If user types "exit", break the loop
        if (args[0] != NULL && strcmp(args[0], "exit") == 0) {
            printf("Exiting SurpriseShell... until next time!\n");
            break;
        }

        // Execute command
        if (args[0] != NULL) {
            execute_command(args);
        }
    }

    free(cmd);
}

int main() {
    printf("Welcome to SurpriseShell! Be ready for surprises!\n");
    shell_loop();
    return 0;
}