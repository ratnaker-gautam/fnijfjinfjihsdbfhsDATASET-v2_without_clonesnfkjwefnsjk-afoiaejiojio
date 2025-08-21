//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: realistic
/*
 * A simple Unix-like shell in C
 *
 * This program reads commands from the user and executes them.
 *
 * Usage:
 *   $ ./shell
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CMD_SIZE 1024

int main() {
    char cmd[MAX_CMD_SIZE];

    while (1) {
        printf("$ ");
        fgets(cmd, MAX_CMD_SIZE, stdin);

        if (strcmp(cmd, "exit\n") == 0) {
            printf("Bye!\n");
            break;
        }

        char *args[MAX_CMD_SIZE];
        int argc = 0;
        char *p = strtok(cmd, " ");
        while (p != NULL) {
            args[argc++] = p;
            p = strtok(NULL, " ");
        }

        if (argc == 0) {
            continue;
        }

        if (fork() == 0) {
            execvp(args[0], args);
            printf("Command not found: %s\n", args[0]);
            exit(1);
        }

        wait(NULL);
    }

    return 0;
}