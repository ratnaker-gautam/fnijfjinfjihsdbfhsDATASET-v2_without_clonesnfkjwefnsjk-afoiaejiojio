//Falcon-180B DATASET v1.0 Category: System administration ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_COMMANDS 100
#define MAX_ARG_LENGTH 100

char *commands[MAX_COMMANDS];
int num_commands = 0;

void execute_command(char **args) {
    pid_t pid;
    int status;

    if (args[0] == NULL) {
        fprintf(stderr, "Error: Command not found.\n");
        return;
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        return;
    } else if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            perror("execvp");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }
}

void add_command(char *command) {
    if (num_commands >= MAX_COMMANDS) {
        fprintf(stderr, "Error: Too many commands.\n");
        return;
    }

    commands[num_commands] = strdup(command);
    num_commands++;
}

int main() {
    char input[MAX_ARG_LENGTH];
    char *args[MAX_ARG_LENGTH];
    int num_args = 0;
    int i;

    signal(SIGINT, SIG_IGN);

    printf("Enter commands (type 'exit' to quit):\n");

    while (fgets(input, MAX_ARG_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0) {
            break;
        }

        args[num_args] = strtok(input, " ");
        num_args = 0;

        while (args[num_args]!= NULL) {
            num_args++;
            args[num_args] = strtok(NULL, " ");
        }

        add_command(input);
    }

    for (i = 0; i < num_commands; i++) {
        execute_command(args);
    }

    return 0;
}