//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: sophisticated
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>

#define SIZE_MAX 4096

const char* prompt = "myshell> ";

int main() {
    char command[SIZE_MAX];
    while (1) {
        printf("%s", prompt);
        fflush(stdout);
        if (fgets(command, SIZE_MAX, stdin) == NULL) {
            printf("\n");
            break;
        }
        if (strlen(command) > 0 && command[strlen(command) - 1] == '\n') {
            command[strlen(command) - 1] = '\0';
        }
        if (strcmp(command, "") == 0) {
            continue;
        }
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            continue;
        } else if (pid == 0) {
            if (execlp("/bin/sh", "sh", "-c", command, NULL) == -1) {
                perror("execlp");
                exit(1);
            }
        } else {
            int status;
            if (waitpid(pid, &status, 0) == -1) {
                perror("waitpid");
                continue;
            }
            if (WIFEXITED(status)) {
                if (WEXITSTATUS(status) != 0) {
                    printf("Command \"%s\" exited with status %d.\n", command, WEXITSTATUS(status));
                }
            } else if (WIFSIGNALED(status)) {
                printf("Command \"%s\" terminated by signal %d.\n", command, WTERMSIG(status));
            } else if (WIFSTOPPED(status)) {
                printf("Command \"%s\" stopped by signal %d.\n", command, WSTOPSIG(status));
            } else {
                printf("Unknown error occurred with command \"%s\".\n", command);
            }
        }
    }
    return 0;
}