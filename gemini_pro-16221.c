//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 1024

char *prompt = "apoc> ";

int main()
{
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];
    int status;

    while (1) {
        printf("%s", prompt);
        fflush(stdout);

        if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
            if (feof(stdin)) {
                printf("\n");
                exit(EXIT_SUCCESS);
            } else {
                perror("fgets");
                exit(EXIT_FAILURE);
            }
        }

        // Parse the line into arguments.
        int argc = 0;
        char *token = strtok(line, " \t\n");
        while (token != NULL && argc < MAX_ARGS) {
            args[argc++] = token;
            token = strtok(NULL, " \t\n");
        }

        // Execute the command.
        if (argc == 0) {
            continue;
        } else if (strcmp(args[0], "exit") == 0) {
            exit(EXIT_SUCCESS);
        } else if (strcmp(args[0], "cd") == 0) {
            if (argc < 2) {
                fprintf(stderr, "cd: missing argument\n");
            } else if (chdir(args[1]) == -1) {
                perror("cd");
            }
        } else {
            pid_t pid = fork();
            if (pid == -1) {
                perror("fork");
            } else if (pid == 0) {
                execvp(args[0], args);
                perror(args[0]);
                exit(EXIT_FAILURE);
            } else {
                waitpid(pid, &status, 0);
                if (WIFEXITED(status)) {
                    printf("Exit status: %d\n", WEXITSTATUS(status));
                } else if (WIFSIGNALED(status)) {
                    printf("Terminated by signal: %d\n", WTERMSIG(status));
                }
            }
        }
    }

    return 0;
}