//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <signal.h>

#define MAX_COMMANDS 1000
#define BUFFER_SIZE 1024

typedef struct command {
    char *name;
    char *path;
    int pid;
    int status;
} Command;

int num_commands = 0;
Command commands[MAX_COMMANDS];

void sigchld_handler(int signum) {
    while (1) {
        int status;
        pid_t pid = waitpid(-1, &status, WNOHANG);

        if (pid <= 0) {
            break;
        }

        for (int i = 0; i < num_commands; i++) {
            if (commands[i].pid == pid) {
                commands[i].status = status;
                break;
            }
        }
    }
}

int launch_command(char *command) {
    char **args = NULL;
    pid_t pid;

    if (num_commands >= MAX_COMMANDS) {
        fprintf(stderr, "Too many commands running.\n");
        return 1;
    }

    args = malloc(sizeof(char *) * 3);
    if (args == NULL) {
        fprintf(stderr, "Out of memory.\n");
        return 1;
    }

    args[0] = strdup("/bin/sh");
    args[1] = strdup("-c");
    args[2] = strdup(command);

    pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Failed to fork.\n");
        free(args[2]);
        free(args[1]);
        free(args[0]);
        free(args);
        return 1;
    } else if (pid == 0) {
        execvp(args[0], args);
        fprintf(stderr, "Failed to execute command.\n");
        exit(1);
    } else {
        commands[num_commands].name = strdup(command);
        commands[num_commands].path = strdup("/bin/sh");
        commands[num_commands].pid = pid;
        commands[num_commands].status = 0;
        num_commands++;

        free(args[2]);
        free(args[1]);
        free(args[0]);
        free(args);

        return 0;
    }
}

void print_status() {
    for (int i = 0; i < num_commands; i++) {
        printf("%s (%d)\n", commands[i].name, commands[i].status);
    }
}

int main() {
    signal(SIGCHLD, sigchld_handler);

    char input[BUFFER_SIZE];

    printf("Enter commands:\n");

    while (fgets(input, BUFFER_SIZE, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0';
        launch_command(input);
    }

    while (num_commands > 0) {
        sleep(1);
        print_status();
    }

    return 0;
}