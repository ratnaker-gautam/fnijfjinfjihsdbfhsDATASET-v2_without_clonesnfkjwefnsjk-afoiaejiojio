//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARGS 100

void sigchld_handler(int signo) {
    // Handle the termination of child processes
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

void execute_command(char *cmd) {
    char *args[MAX_ARGS];
    int background = 0;

    // Check if the command should be run in the background
    if (cmd[strlen(cmd) - 1] == '&') {
        background = 1;
        cmd[strlen(cmd) - 1] = '\0';  // Remove '&' from the command
    }

    // Tokenize the command into arguments
    char *token = strtok(cmd, " \n");
    int i = 0;
    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL;  // NULL-terminate the argument list

    pid_t pid = fork();
    if (pid == -1) {
        perror("Fork failed");
        return;
    }

    if (pid == 0) {  // Child process
        if (execvp(args[0], args) == -1) {
            perror("Command execution failed");
            exit(EXIT_FAILURE);
        }
    } else {  // Parent process
        if (background) {
            printf("Started background process with PID %d\n", pid);
        } else {
            waitpid(pid, NULL, 0);  // Wait for foreground process to finish
        }
    }
}

int main() {
    struct sigaction sa;
    sa.sa_handler = sigchld_handler;
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigaction(SIGCHLD, &sa, NULL);

    char cmd[MAX_CMD_LENGTH];

    while (1) {
        printf("myshell> ");
        if (fgets(cmd, sizeof(cmd), stdin) == NULL) {
            break;  // Exit on EOF
        }
        // Ignore empty commands
        if (strlen(cmd) <= 1) {
            continue;
        }
        execute_command(cmd);
    }

    return 0;
}