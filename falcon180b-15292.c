//Falcon-180B DATASET v1.0 Category: System administration ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 128

typedef struct {
    char *args[MAX_ARGS];
    int num_args;
} command_t;

void execute_command(command_t *command) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid == 0) {
        if (command->num_args > 0) {
            execvp(command->args[0], command->args);
        } else {
            execlp("sh", "sh", "-c", command->args[0], NULL);
        }

        fprintf(stderr, "Error: Failed to execute command\n");
        exit(1);
    } else if (pid < 0) {
        fprintf(stderr, "Error: Failed to fork\n");
        exit(1);
    }

    waitpid(pid, &status, WUNTRACED);
}

void handle_input(char *input, command_t *command) {
    char *token;
    int num_args = 0;

    token = strtok(input, " ");
    while (token!= NULL) {
        if (num_args >= MAX_ARGS) {
            fprintf(stderr, "Error: Too many arguments\n");
            exit(1);
        }

        command->args[num_args] = token;
        num_args++;

        token = strtok(NULL, " ");
    }

    command->num_args = num_args;
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    command_t command;

    memset(&command, 0, sizeof(command_t));

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "exit\n") == 0) {
            break;
        }

        handle_input(input, &command);
        execute_command(&command);
    }

    return 0;
}