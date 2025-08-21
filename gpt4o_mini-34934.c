//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARG_LEN 100
#define MAX_NUM_ARGS 10

void execute_command(char *command);
void parse_command(char *command, char **args);
int is_builtin_command(char **args);
void execute_builtin_command(char **args);

int main() {
    char command[MAX_CMD_LEN];

    while (1) {
        printf("myshell> ");
        fflush(stdout);
        
        if (!fgets(command, sizeof(command), stdin)) {
            perror("fgets failed");
            exit(EXIT_FAILURE);
        }

        // Remove trailing newline character
        command[strcspn(command, "\n")] = 0;

        // If command is empty, continue
        if (strlen(command) == 0) {
            continue;
        }

        execute_command(command);
    }

    return 0;
}

void execute_command(char *command) {
    char *args[MAX_NUM_ARGS];
    parse_command(command, args);

    if (is_builtin_command(args)) {
        execute_builtin_command(args);
        return;
    }

    pid_t pid = fork();
    if (pid == 0) { // Child process
        execvp(args[0], args);
        perror("execvp failed"); // Exec only returns on error
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("fork failed");
    } else { // Parent process
        int background = 0;
        for (int i = 0; args[i] != NULL; i++) {
            if (strcmp(args[i], "&") == 0) {
                background = 1;
                args[i] = NULL; // Remove '&' from args
                break;
            }
        }

        if (!background) {
            wait(NULL); // Wait for child process to complete
        }
    }
}

void parse_command(char *command, char **args) {
    char *token = strtok(command, " ");
    int index = 0;

    while (token != NULL && index < MAX_NUM_ARGS - 1) {
        args[index++] = token;
        token = strtok(NULL, " ");
    }

    args[index] = NULL; // Null-terminate the args array
}

int is_builtin_command(char **args) {
    return (strcmp(args[0], "cd") == 0 || strcmp(args[0], "exit") == 0);
}

void execute_builtin_command(char **args) {
    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "cd: missing argument\n");
        } else {
            if (chdir(args[1]) != 0) {
                perror("cd failed");
            }
        }
    } else if (strcmp(args[0], "exit") == 0) {
        exit(0);
    }
}