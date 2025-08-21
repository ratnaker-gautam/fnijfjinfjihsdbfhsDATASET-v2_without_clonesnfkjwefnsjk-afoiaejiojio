//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_ARGS 10

void execute_command(char *argv[]) {
    pid_t pid = fork();
    if (pid == 0) {
        execvp(argv[0], argv);
        perror("execvp");
        exit(1);
    } else {
        int status;
        waitpid(pid, &status, 0);
    }
}

void parse_command(char *line, char *argv[]) {
    int argc = 0;
    char *token = strtok(line, " ");
    while (token != NULL && argc < MAX_ARGS) {
        argv[argc++] = token;
        token = strtok(NULL, " ");
    }
    argv[argc] = NULL;
}

void main_loop() {
    char line[1024];
    char *argv[MAX_ARGS];
    while (1) {
        printf("myshell> ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }
        if (strlen(line) == 1) {
            continue;
        }
        parse_command(line, argv);
        if (strcmp(argv[0], "exit") == 0) {
            break;
        }
        execute_command(argv);
    }
}

int main() {
    main_loop();
    return 0;
}