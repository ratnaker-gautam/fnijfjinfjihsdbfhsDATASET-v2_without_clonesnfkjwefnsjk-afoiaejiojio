//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 16
#define MAX_PATH_LEN 256

void parse_cmd(char *line, char *argv[]) {
    int argc = 0;
    char *pch;
    pch = strtok(line, " ");
    while (pch != NULL && argc < MAX_ARGS) {
        argv[argc++] = pch;
        pch = strtok(NULL, " ");
    }
    argv[argc] = NULL;
}

int execute_cmd(char *argv[]) {
    pid_t pid;
    int status;
    pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    } else if (pid == 0) {
        if (execvp(argv[0], argv) == -1) {
            perror("execvp");
            exit(EXIT_FAILURE);
        }
    } else {
        waitpid(pid, &status, 0);
        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);
        } else if (WIFSIGNALED(status)) {
            return WTERMSIG(status);
        } else {
            return -1;
        }
    }
}

int main() {
    char line[MAX_CMD_LEN];
    char *argv[MAX_ARGS];
    int ret;
    while (1) {
        printf("# ");
        fflush(stdout);
        if (!fgets(line, MAX_CMD_LEN, stdin)) {
            break;
        }
        parse_cmd(line, argv);
        ret = execute_cmd(argv);
        if (ret == -1) {
            perror("execute_cmd");
            exit(EXIT_FAILURE);
        }
    }
    return 0;
}