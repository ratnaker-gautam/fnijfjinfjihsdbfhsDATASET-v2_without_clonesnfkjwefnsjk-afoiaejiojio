//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    char **args;
    int num_args;
} Command;

int execute_command(Command *command) {
    pid_t pid;
    int status;

    switch (command->num_args) {
        case 0:
            return 1;
        case 1:
            return system(command->args[0]);
        default:
            pid = fork();

            if (pid == -1) {
                perror("fork");
                return 1;
            } else if (pid == 0) {
                execvp(command->args[0], command->args);
                perror("execvp");
                exit(1);
            } else {
                waitpid(pid, &status, 0);
                return WEXITSTATUS(status);
            }
    }
}

int main() {
    char input[MAX_LINE_LENGTH];
    char *line;
    Command command;

    while (1) {
        printf("> ");
        fgets(input, MAX_LINE_LENGTH, stdin);

        line = strtok(input, "\n");
        command.num_args = 0;

        while (line!= NULL) {
            command.args[command.num_args++] = line;
            line = strtok(NULL, " ");
        }

        if (command.num_args == 0) {
            continue;
        }

        execute_command(&command);
    }

    return 0;
}