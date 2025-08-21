//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

char **split_command(char *command) {
    int argc = 0, i = 0;
    char **argv = NULL;

    for (char *token = strtok(command, DELIM); token!= NULL; token = strtok(NULL, DELIM)) {
        argv = realloc(argv, sizeof(char *) * ++argc);
        argv[argc - 1] = strdup(token);
    }

    return argv;
}

pid_t fork() {
    pid_t pid = fork();

    if (pid == 0) {
        setsid();
    }

    return pid;
}

int execute_command(char **argv) {
    pid_t pid = fork();

    if (pid == 0) {
        if (execvp(argv[0], argv) == -1) {
            perror("Failed to execute command");
            exit(EXIT_FAILURE);
        }
    } else if (pid < 0) {
        perror("Failed to fork");
        exit(EXIT_FAILURE);
    } else {
        int status;
        waitpid(pid, &status, 0);
    }

    return 0;
}

void loop(char **environ) {
    printf("> ");
    fflush(stdout);

    char input[MAX_COMMAND_LENGTH];
    if (fgets(input, MAX_COMMAND_LENGTH, stdin) == NULL) {
        exit(EXIT_FAILURE);
    }

    char *command = strtok(input, "\n");
    char **argv = split_command(command);

    execute_command(argv);
}

int main(int argc, char **argv, char **environ) {
    loop(environ);

    return 0;
}