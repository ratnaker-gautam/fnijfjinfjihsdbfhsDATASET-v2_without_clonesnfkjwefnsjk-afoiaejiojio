//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ARGS 100

int main(int argc, char *argv[]) {
    char *args[MAX_ARGS];
    int num_args = 0;

    while (1) {
        printf("My shell>> ");
        fflush(stdout);

        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            if (c == ' ') {
                args[num_args++] = NULL;
            } else if (c == '\t') {
                args[num_args++] = "\\t";
            } else {
                args[num_args] = realloc(args[num_args], sizeof(char) * (strlen(args[num_args]) + 2));
                args[num_args][strlen(args[num_args])] = c;
                args[num_args][strlen(args[num_args]) + 1] = '\0';
            }
        }

        if (num_args == 0) {
            continue;
        }

        args[num_args] = NULL;

        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        int pid = fork();

        if (pid == 0) {
            execvp(args[0], args);
            perror("Error");
            exit(1);
        } else {
            waitpid(pid, NULL, 0);
        }

        num_args = 0;
    }

    return 0;
}