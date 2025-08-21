//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS_COUNT 1024
#define MAX_ENVIRONMENT_VARIABLES_COUNT 1024
#define MAX_ENVIRONMENT_VARIABLE_LENGTH 1024

char **environ;

void init_environ() {
    environ = calloc(MAX_ENVIRONMENT_VARIABLES_COUNT, sizeof(char*));
}

void add_environ_variable(const char *name, const char *value) {
    int index = 0;
    while (environ[index]) {
        index++;
    }
    environ[index] = calloc(strlen(name) + strlen(value) + 2, sizeof(char));
    sprintf(environ[index], "%s=%s", name, value);
}

int main(int argc, char **argv) {
    int status;
    pid_t child_pid;
    int i;

    init_environ();

    if (argc == 1) {
        fprintf(stderr, "Usage: %s command [argument...]\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "cd") == 0) {
        if (argc < 3) {
            fprintf(stderr, "Usage: %s cd [directory]\n", argv[0]);
            return 1;
        }
        if (chdir(argv[2])!= 0) {
            perror("chdir");
            return 1;
        }
        return 0;
    }

    if (strcmp(argv[1], "exit") == 0) {
        return 0;
    }

    for (i = 2; i < argc; i++) {
        add_environ_variable(argv[i], "");
    }

    child_pid = fork();
    if (child_pid == 0) {
        execvp(argv[1], argv + 1);
        perror("execvp");
        return 1;
    } else if (child_pid < 0) {
        perror("fork");
        return 1;
    } else {
        waitpid(child_pid, &status, 0);
        return WEXITSTATUS(status);
    }
}