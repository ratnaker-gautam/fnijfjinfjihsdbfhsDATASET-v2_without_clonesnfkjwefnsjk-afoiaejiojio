//Falcon-180B DATASET v1.0 Category: System administration ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        // Do nothing
    }
}

int launch_shell() {
    char *args[MAX_ARGUMENTS];
    int argc = 0;
    char input[MAX_COMMAND_LENGTH];

    printf("Shell> ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    char *token = strtok(input, DELIM);
    while (token!= NULL) {
        args[argc++] = token;
        token = strtok(NULL, DELIM);
    }
    args[argc] = NULL;

    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } else {
        waitpid(pid, NULL, 0);
    }

    return 0;
}

int main() {
    signal(SIGCHLD, sigchld_handler);

    while (1) {
        launch_shell();
    }

    return 0;
}