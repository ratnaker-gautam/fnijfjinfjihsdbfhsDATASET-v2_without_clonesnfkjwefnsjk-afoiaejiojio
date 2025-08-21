//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define MAX_CMD_LEN 1024
#define MAX_CMD_HISTORY 10

// Structure to hold command history
char *cmd_history[MAX_CMD_HISTORY];
int history_count = 0;

void add_to_history(const char *cmd) {
    if (history_count < MAX_CMD_HISTORY) {
        cmd_history[history_count++] = strdup(cmd);
    } else {
        free(cmd_history[0]); // Free the oldest command
        for (int i = 1; i < MAX_CMD_HISTORY; i++) {
            cmd_history[i - 1] = cmd_history[i]; // Shift commands up
        }
        cmd_history[MAX_CMD_HISTORY - 1] = strdup(cmd);
    }
}

void print_history() {
    printf("Command History:\n");
    for (int i = 0; i < history_count; i++) {
        printf("%d: %s\n", i + 1, cmd_history[i]);
    }
}

void free_history() {
    for (int i = 0; i < history_count; i++) {
        free(cmd_history[i]);
    }
}

void sigchld_handler(int signo) {
    (void) signo; // Avoid unused parameter warning
    // Reap all dead processes
    while(waitpid(-1, NULL, WNOHANG) > 0);
}

int main() {
    signal(SIGCHLD, sigchld_handler); // Handle child termination

    char cmd[MAX_CMD_LEN];
    char *args[100];
    char *token;

    while (1) {
        printf("myshell> ");
        fflush(stdout);
        
        if (!fgets(cmd, sizeof(cmd), stdin)) {
            break; // Exit on EOF
        }

        // Remove newline character at end of the command
        cmd[strcspn(cmd, "\n")] = 0;

        // Check for "exit" command
        if (strcmp(cmd, "exit") == 0) {
            break;
        }

        // Check for "history" command
        if (strcmp(cmd, "history") == 0) {
            print_history();
            continue;
        }

        // Add command to history
        add_to_history(cmd);

        // Parse command
        token = strtok(cmd, " ");
        int i = 0;
        while (token != NULL && i < 99) {
            args[i++] = token;
            token = strtok(NULL, " ");
        }
        args[i] = NULL; // Null-terminate the arguments

        // Handle built-in commands
        if (strcmp(args[0], "cd") == 0) {
            if (i > 1) {
                fprintf(stderr, "cd: too many arguments\n");
            } else {
                if (chdir(args[1]) != 0) {
                    perror("cd");
                }
            }
            continue;
        }

        // Fork a child process for executing commands
        pid_t pid = fork();
        if (pid == 0) {
            // Child process
            execvp(args[0], args);
            perror("execvp");
            exit(EXIT_FAILURE);
        } else if (pid < 0) {
            perror("fork");
        } else {
            // Parent process waits for the child to complete
            wait(NULL);
        }
    }

    free_history();
    return 0;
}