//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define MAX_COMMAND_SIZE 1024
#define MAX_NUM_COMMANDS 100
#define MAX_VAR_SIZE 256

char *history[MAX_NUM_COMMANDS];
int history_count = 0;

void add_to_history(const char *command) {
    if (history_count < MAX_NUM_COMMANDS) {
        history[history_count] = strdup(command);
        history_count++;
    } else {
        free(history[0]);
        for (int i = 1; i < MAX_NUM_COMMANDS; i++) {
            history[i - 1] = history[i];
        }
        history[MAX_NUM_COMMANDS - 1] = strdup(command);
    }
}

void print_history() {
    for (int i = 0; i < history_count; i++) {
        printf("%d: %s\n", i + 1, history[i]);
    }
}

void sigchld_handler(int signo) {
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

void execute_command(char *command) {
    char *argv[MAX_NUM_COMMANDS];
    char *token = strtok(command, " \n");
    int argc = 0;

    while (token != NULL) {
        argv[argc++] = token;
        token = strtok(NULL, " \n");
    }
    argv[argc] = NULL;

    if (argc == 0) return;

    if (strcmp(argv[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(argv[0], "history") == 0) {
        print_history();
    } else if (strcmp(argv[0], "cd") == 0) {
        if (argc > 1) {
            if (chdir(argv[1]) != 0) {
                perror("cd failed");
            }
        } else {
            fprintf(stderr, "cd: missing argument\n");
        }
    } else {
        pid_t pid = fork();
        if (pid == 0) {
            // Child process
            execvp(argv[0], argv);
            perror("exec failed");
            exit(1);
        } else if (pid > 0) {
            // Parent process
            wait(NULL);
        } else {
            perror("fork failed");
        }
    }
}

int main() {
    struct sigaction sa;
    sa.sa_handler = sigchld_handler;
    sigaction(SIGCHLD, &sa, NULL);

    char command[MAX_COMMAND_SIZE];

    while (1) {
        printf("myshell> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break; // End of input
        }

        add_to_history(command);
        execute_command(command);
    }

    // Free history memory
    for (int i = 0; i < history_count; i++) {
        free(history[i]);
    }

    return 0;
}