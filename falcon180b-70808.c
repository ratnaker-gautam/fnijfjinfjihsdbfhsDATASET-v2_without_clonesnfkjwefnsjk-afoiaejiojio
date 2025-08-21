//Falcon-180B DATASET v1.0 Category: System administration ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " "

typedef struct {
    char *command;
    char **arguments;
    int num_arguments;
} command_t;

void execute_command(command_t *command) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Fork failed: %s\n", strerror(errno));
        exit(1);
    } else if (pid == 0) {
        execvp(command->command, command->arguments);
        fprintf(stderr, "Execvp failed: %s\n", strerror(errno));
        exit(1);
    } else {
        waitpid(pid, &status, 0);
    }
}

int main(int argc, char *argv[]) {
    char input_buffer[MAX_COMMAND_LENGTH];
    command_t command;

    while (1) {
        fprintf(stdout, "> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        command.command = strtok(input_buffer, DELIM);

        if (command.command == NULL) {
            continue;
        }

        command.num_arguments = 0;
        command.arguments = malloc(MAX_ARGUMENTS * sizeof(char *));

        char *token = strtok(NULL, DELIM);

        while (token!= NULL && command.num_arguments < MAX_ARGUMENTS) {
            command.arguments[command.num_arguments] = token;
            command.num_arguments++;
            token = strtok(NULL, DELIM);
        }

        execute_command(&command);

        for (int i = 0; i < command.num_arguments; i++) {
            free(command.arguments[i]);
        }
        free(command.arguments);
    }

    return 0;
}