//Falcon-180B DATASET v1.0 Category: System administration ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_BACKGROUND_PROCESSES 10

int background_processes = 0;

void execute_command(char *command) {
    pid_t pid;
    int status;

    if (background_processes >= MAX_BACKGROUND_PROCESSES) {
        printf("Too many background processes running.\n");
        return;
    }

    if (command[0] == '&') {
        command[0] = '\0';
        background_processes++;
        pid = fork();

        if (pid == 0) {
            execlp("bash", "bash", "-c", command, NULL);
            exit(1);
        } else if (pid == -1) {
            perror("fork");
        }
    } else {
        pid = fork();

        if (pid == 0) {
            execlp("bash", "bash", "-c", command, NULL);
            exit(1);
        } else if (pid == -1) {
            perror("fork");
        } else {
            waitpid(pid, &status, 0);
        }
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *token;
    pid_t pid;
    int status;

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        execute_command(token);
    }

    return 0;
}