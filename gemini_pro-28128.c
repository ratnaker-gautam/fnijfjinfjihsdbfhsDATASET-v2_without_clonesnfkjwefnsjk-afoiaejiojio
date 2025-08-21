//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ARGS 64

void parse_line(char *line, char **args) {
    int i = 0;
    char *token;

    token = strtok(line, " ");
    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;
}

int execute_command(char **args) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    } else if (pid == 0) {
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
        return WEXITSTATUS(status);
    }
}

int main(int argc, char **argv) {
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];
    int status;

    while (1) {
        printf("> ");
        if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
            printf("\n");
            break;
        }
        if (strcmp(line, "exit\n") == 0) {
            break;
        }
        parse_line(line, args);
        status = execute_command(args);
        if (status != 0) {
            printf("error: %d\n", status);
        }
    }

    return 0;
}