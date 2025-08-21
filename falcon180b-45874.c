//Falcon-180B DATASET v1.0 Category: System administration ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_BACKGROUND_PROCESSES 10

int num_background_processes = 0;

void execute_command(char *command) {
    pid_t pid;
    int status;

    if (num_background_processes >= MAX_BACKGROUND_PROCESSES) {
        printf("Error: Too many background processes running.\n");
        return;
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        return;
    } else if (pid == 0) {
        if (execvp(command, NULL) == -1) {
            perror("execvp");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }
}

void run_shell() {
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (input[0] == '\n') {
            continue;
        }

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        execute_command(command);
    }
}

int main() {
    run_shell();

    return 0;
}