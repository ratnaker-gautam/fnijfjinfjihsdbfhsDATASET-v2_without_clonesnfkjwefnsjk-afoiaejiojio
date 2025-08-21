//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"
#define PIPE_READ_END 0
#define PIPE_WRITE_END 1

char **split_command(char *command) {
    int argc = 0;
    char **argv = NULL;
    char *token;

    argv = malloc((MAX_COMMAND_LENGTH / strlen(DELIM)) * sizeof(char*));

    token = strtok(command, DELIM);
    while (token!= NULL) {
        argv[argc] = token;
        argc++;
        if (argc >= MAX_COMMAND_LENGTH / strlen(DELIM)) {
            printf("Error: Command too long\n");
            exit(1);
        }
        token = strtok(NULL, DELIM);
    }
    argv[argc] = NULL;

    return argv;
}

pid_t fork_and_exec(char **argv) {
    pid_t child_pid;

    child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        exit(1);
    } else if (child_pid == 0) {
        execvp(argv[0], argv);
        perror("execvp");
        exit(1);
    }

    return child_pid;
}

void handle_signal(int signum) {
    switch (signum) {
        case SIGINT:
        case SIGTERM:
            printf("Exiting...\n");
            exit(0);
        default:
            printf("Received signal %d\n", signum);
    }
}

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    char **argv;
    pid_t child_pid;
    int status;

    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        argv = split_command(input_buffer);
        child_pid = fork_and_exec(argv);

        if (child_pid == -1) {
            perror("fork_and_exec");
            exit(1);
        }

        waitpid(child_pid, &status, 0);
    }

    return 0;
}