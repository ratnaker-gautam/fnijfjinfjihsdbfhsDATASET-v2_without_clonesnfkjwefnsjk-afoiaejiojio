//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 32

void print_funny_message() {
    printf("Oh no! Looks like you're trying to run a command that doesn't exist. Don't you know any better?\n");
}

int main() {
    char cmd[MAX_CMD_LEN];
    char *args[MAX_ARGS];
    int status;

    while (1) {
        printf("What's cookin', good lookin'? I'm your shell, ready to take your orders. Just type in a command and hit enter, and I'll do my best to make it happen.\n");
        fgets(cmd, MAX_CMD_LEN, stdin);

        if (strcmp(cmd, "exit\n") == 0) {
            printf("Later, skater! It's been a slice.\n");
            break;
        }

        int num_args = 0;
        char *token = strtok(cmd, " ");
        while (token != NULL && num_args < MAX_ARGS) {
            args[num_args++] = token;
            token = strtok(NULL, " ");
        }
        args[num_args] = NULL;

        if (fork() == 0) {
            if (execvp(args[0], args) == -1) {
                print_funny_message();
                exit(1);
            }
        } else {
            wait(&status);
            if (WIFEXITED(status) && WEXITSTATUS(status) != 0) {
                printf("Oops! Looks like that command didn't go so well. Maybe try something else?\n");
            }
        }
    }

    return 0;
}