//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_LINE_LENGTH 1024

// function prototypes
void execute_command(char **args);
int build_command(char *line, char **args);
void signal_handler(int signum);

int main(void) {
    char input[MAX_LINE_LENGTH];
    char *args[MAX_LINE_LENGTH/2];
    pid_t pid;

    signal(SIGINT, signal_handler);

    while (1) {
        printf("> ");
        if (fgets(input, MAX_LINE_LENGTH, stdin) == NULL) {
            printf("\n");
            break;
        }

        if (build_command(input, args) == 0) {
            execute_command(args);
        }

        memset(input, 0, MAX_LINE_LENGTH);
        memset(args, 0, MAX_LINE_LENGTH/2);
    }

    return 0;
}

int build_command(char *line, char **args) {
    int argc = 0;
    char *token;

    token = strtok(line, " ");
    while (token!= NULL) {
        args[argc++] = token;
        token = strtok(NULL, " ");
        if (argc >= MAX_LINE_LENGTH/2) {
            printf("Error: command too long\n");
            return -1;
        }
    }

    args[argc] = NULL;
    return argc;
}

void execute_command(char **args) {
    pid_t pid;
    int status;

    if (args[0] == NULL) {
        return;
    }

    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            printf("Error: expected directory\n");
        } else {
            if (chdir(args[1])!= 0) {
                perror("chdir");
            }
        }
    } else {
        pid = fork();

        if (pid == -1) {
            perror("fork");
        } else if (pid == 0) {
            if (execvp(args[0], args) == -1) {
                perror("execvp");
            }
            exit(EXIT_FAILURE);
        } else {
            waitpid(pid, &status, 0);
        }
    }
}

void signal_handler(int signum) {
    if (signum == SIGINT) {
        printf("\n");
    }
}