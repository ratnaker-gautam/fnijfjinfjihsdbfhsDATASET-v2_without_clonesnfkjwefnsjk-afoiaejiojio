//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 256
#define DELIM " \t\r\n\a"

char *builtins[] = {
    "cd",
    "exit"
};

int num_builtins() {
    return sizeof(builtins) / sizeof(char *);
}

int is_builtin(char *command) {
    int i;
    for (i = 0; i < num_builtins(); i++) {
        if (strcmp(command, builtins[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int launch_shell() {
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        char *command = strtok(input, DELIM);
        if (command == NULL) {
            continue;
        }
        int background = 0;
        if (strcmp(command, "bg") == 0) {
            background = 1;
            command = strtok(NULL, DELIM);
        }
        int pipe = 0;
        if (strcmp(command, "|") == 0) {
            pipe = 1;
            command = strtok(NULL, DELIM);
        }
        if (is_builtin(command)) {
            int status;
            pid_t pid = fork();
            if (pid == 0) {
                if (background) {
                    setsid();
                }
                if (pipe) {
                    dup2(0, 1);
                    close(0);
                }
                status = system(command);
                exit(status);
            } else {
                waitpid(pid, &status, 0);
            }
        } else {
            pid_t pid = fork();
            if (pid == 0) {
                if (background) {
                    setsid();
                }
                if (pipe) {
                    dup2(0, 1);
                    close(0);
                }
                execlp(command, command, NULL);
                exit(1);
            } else {
                waitpid(pid, NULL, 0);
            }
        }
    }
    return 0;
}

int main(int argc, char **argv) {
    launch_shell();
    return 0;
}