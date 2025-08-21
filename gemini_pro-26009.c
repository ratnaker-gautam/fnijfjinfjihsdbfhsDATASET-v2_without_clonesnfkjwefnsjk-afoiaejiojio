//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <pwd.h>
#include <errno.h>
#include <ctype.h>
#include <string.h>
#include <fcntl.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

void print_help() {
    printf("Usage: paranoid_shell [-h] [-v]\n");
    printf("A paranoid Unix-like shell.\n");
    printf("\n");
    printf("Options:\n");
    printf("  -h  Print this help message and exit.\n");
    printf("  -v  Verbose mode.\n");
}

int main(int argc, char **argv) {
    char line[MAX_LINE];

    int verbose = 0;

    int ch;
    while ((ch = getopt(argc, argv, "hv")) != -1) {
        switch (ch) {
        case 'h':
            print_help();
            exit(EXIT_SUCCESS);
        case 'v':
            verbose = 1;
            break;
        default:
            fprintf(stderr, "Unknown option: %c\n", ch);
            print_help();
            exit(EXIT_FAILURE);
        }
    }

    while (1) {
        // Display prompt
        if (verbose) {
            printf("paranoid_shell> ");
        }
        fflush(stdout);

        // Read input
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }

        // Remove newline
        line[strlen(line) - 1] = '\0';

        // Check for empty line
        if (strcmp(line, "") == 0) {
            continue;
        }

        // Tokenize line
        char *args[MAX_ARGS];
        int num_args = 0;
        char *token = strtok(line, " ");
        while (token != NULL) {
            args[num_args++] = token;
            token = strtok(NULL, " ");
        }

        // Check for built-in commands

        if (strcmp(args[0], "exit") == 0) {
            exit(EXIT_SUCCESS);
        } else if (strcmp(args[0], "cd") == 0) {
            if (chdir(args[1]) != 0) {
                perror("chdir");
            }
        } else if (strcmp(args[0], "pwd") == 0) {
            char buf[MAX_LINE];
            if (getcwd(buf, sizeof(buf)) == NULL) {
                perror("getcwd");
            } else {
                printf("%s\n", buf);
            }

            // Execute external command
        } else {
            pid_t pid = fork();
            if (pid == -1) {
                perror("fork");
            } else if (pid == 0) {
                // Child
                execvp(args[0], args);

                // Child should never get here
                perror("execvp");
                exit(EXIT_FAILURE);
            } else {
                // Parent
                if (verbose) {
                    printf("Process %d started.\n", pid);
                }

                int status;
                if (waitpid(pid, &status, 0) == -1) {
                    perror("waitpid");
                } else if (WIFEXITED(status)) {
                    if (verbose) {
                        printf("Process %d exited with status %d.\n", pid, WEXITSTATUS(status));
                    }
                } else if (WIFSIGNALED(status)) {
                    if (verbose) {
                        printf("Process %d exited due to signal %d.\n", pid, WTERMSIG(status));
                    }
                }
            }
        }
    }

    return EXIT_SUCCESS;
}