//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_ARGS 100
#define MAX_LINE 1024

void parse_args(char *line, char **args) {
    int i = 0;
    char *token = strtok(line, " ");
    while (token != NULL && i < MAX_ARGS) {
        args[i] = token;
        token = strtok(NULL, " ");
        i++;
    }
    args[i] = NULL;
}

int main() {
    char line[MAX_LINE];
    char *args[MAX_ARGS];

    while (1) {
        printf("[skyOS] $ ");
        fgets(line, MAX_LINE, stdin);

        parse_args(line, args);
        if (strcmp(args[0], "exit") == 0) {
            exit(0);
        } else if (strcmp(args[0], "cd") == 0) {
            if (args[1] == NULL) {
                printf("Usage: cd <directory>\n");
            } else {
                chdir(args[1]);
            }
        } else {
            int pid = fork();
            if (pid == 0) {
                execvp(args[0], args);
                printf("Error: failed to execute %s\n", args[0]);
                exit(1);
            } else {
                wait(NULL);
            }
        }
    }

    return 0;
}