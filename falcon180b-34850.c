//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 1024
#define DELIMITER " "

typedef struct {
    char **arguments;
    int argument_count;
} Command;

void execute_command(Command *command) {
    pid_t pid;
    int status;

    if (command->argument_count == 0) {
        fprintf(stderr, "Error: No command specified.\n");
        return;
    }

    pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Error: Fork failed.\n");
        return;
    } else if (pid == 0) {
        if (execvp(command->arguments[0], command->arguments) == -1) {
            fprintf(stderr, "Error: %s not found.\n", command->arguments[0]);
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }
}

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    Command command;

    command.arguments = NULL;
    command.argument_count = 0;

    while (fgets(input_buffer, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        char *token = strtok(input_buffer, DELIMITER);

        while (token!= NULL) {
            if (command.argument_count >= MAX_ARGUMENTS) {
                fprintf(stderr, "Error: Too many arguments.\n");
                break;
            }

            command.arguments = realloc(command.arguments, sizeof(char *) * (command.argument_count + 1));
            command.arguments[command.argument_count] = strdup(token);
            command.argument_count++;

            token = strtok(NULL, DELIMITER);
        }

        execute_command(&command);

        for (int i = 0; i < command.argument_count; i++) {
            free(command.arguments[i]);
        }

        command.argument_count = 0;
        command.arguments = NULL;
    }

    return 0;
}