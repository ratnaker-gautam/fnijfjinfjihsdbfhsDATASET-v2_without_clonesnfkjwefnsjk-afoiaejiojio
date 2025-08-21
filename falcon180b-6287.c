//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_LINE 1024
#define MAX_ARGS 10
#define WHITESPACE " \t\r\n"
#define DELIM " \t\r\n"

char *args[MAX_ARGS];
int num_args;

void spawn(char *cmd) {
    pid_t pid;
    int status;

    if ((pid = fork()) == -1) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        if (execvp(cmd, args) == -1) {
            perror("execvp");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }
}

void handle_signal(int signum) {
    switch (signum) {
        case SIGINT:
            puts("Exiting...");
            exit(0);
        case SIGCHLD:
            break;
        default:
            fprintf(stderr, "Received signal %d\n", signum);
            break;
    }
}

int main() {
    signal(SIGINT, handle_signal);
    signal(SIGCHLD, handle_signal);

    char input[MAX_LINE];
    while (fgets(input, MAX_LINE, stdin)!= NULL) {
        char *token = strtok(input, WHITESPACE);
        if (token == NULL) {
            continue;
        }

        num_args = 0;
        while (num_args < MAX_ARGS && args[num_args]!= NULL) {
            if (strcmp(args[num_args], token) == 0) {
                break;
            }
            num_args++;
        }

        if (num_args == 0) {
            args[num_args++] = strdup(token);
        } else {
            fprintf(stderr, "Command not found: %s\n", token);
        }
    }

    return 0;
}