//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <string.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 1024

int main() {
    while (1) {
        printf("$> ");
        fflush(stdout);

        char line[MAX_LINE_LENGTH];
        fgets(line, MAX_LINE_LENGTH, stdin);

        char *args[MAX_ARGS];
        int num_args = 0;
        char *token = strtok(line, " ");
        while (token != NULL) {
            args[num_args++] = token;
            token = strtok(NULL, " ");
        }

        if (num_args == 0) {
            continue;
        }

        if (strcmp(args[0], "exit") == 0) {
            return 0;
        }
        else if (strcmp(args[0], "cd") == 0) {
            if (num_args < 2) {
                fprintf(stderr, "cd: missing argument\n");
            }
            else {
                if (chdir(args[1]) != 0) {
                    fprintf(stderr, "cd: %s: no such directory\n", args[1]);
                }
            }
        }
        else {
            int pid = fork();
            if (pid == 0) {
                if (num_args > 1 && strcmp(args[num_args-1], "&") == 0) {
                    args[num_args-1] = NULL;
                    setsid();
                }

                int fd_in = open("/dev/null", O_RDONLY);
                int fd_out = open("/dev/null", O_WRONLY);
                if (dup2(fd_in, STDIN_FILENO) < 0 || dup2(fd_out, STDOUT_FILENO) < 0) {
                    perror("dup2");
                    exit(1);
                }
                close(fd_in);
                close(fd_out);

                if (execvp(args[0], args) < 0) {
                    fprintf(stderr, "%s: command not found\n", args[0]);
                }
                exit(1);
            }
            else {
                int status;
                waitpid(pid, &status, 0);
            }
        }
    }
    return 0;
}