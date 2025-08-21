//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: dynamic
/*
 * shell.c - A basic Unix-like shell program written in C
 *
 * This program reads input from the user and executes commands
 * based on the input.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_BUF_SIZE 1024

int main(int argc, char *argv[]) {
    char buffer[MAX_BUF_SIZE];
    char *command;
    int status;

    while (1) {
        printf("> ");
        fgets(buffer, MAX_BUF_SIZE, stdin);
        command = strtok(buffer, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "exit") == 0) {
            break;
        }

        if (strcmp(command, "cd") == 0) {
            char *newdir = strtok(NULL, " ");
            if (newdir == NULL) {
                fprintf(stderr, "Usage: cd <directory>\n");
                continue;
            }
            chdir(newdir);
            continue;
        }

        if (strcmp(command, "pwd") == 0) {
            char *cwd = getcwd(NULL, 0);
            printf("%s\n", cwd);
            continue;
        }

        pid_t pid = fork();
        if (pid == 0) {
            execl(command, command, NULL);
            exit(1);
        }
        waitpid(pid, &status, 0);
    }

    return 0;
}