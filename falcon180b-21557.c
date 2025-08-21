//Falcon-180B DATASET v1.0 Category: System administration ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 256
#define DELIM " \t\r\n\a"

typedef struct {
    char **arguments;
    int num_arguments;
} Command;

int execute_command(Command *command) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        if (command->num_arguments > 0) {
            execvp(command->arguments[0], command->arguments);
        } else {
            fprintf(stderr, "No command specified.\n");
        }
        exit(EXIT_FAILURE);
    } else {
        waitpid(pid, &status, 0);
        return WEXITSTATUS(status);
    }
}

int main(int argc, char *argv[]) {
    char input_buffer[MAX_COMMAND_LENGTH];
    Command command;
    int num_arguments = 0;
    char *token;

    command.arguments = malloc(MAX_ARGUMENTS * sizeof(char *));

    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        token = strtok(input_buffer, DELIM);
        while (token!= NULL) {
            if (num_arguments >= MAX_ARGUMENTS) {
                fprintf(stderr, "Too many arguments.\n");
                exit(EXIT_FAILURE);
            }
            command.arguments[num_arguments++] = token;
            token = strtok(NULL, DELIM);
        }

        if (num_arguments == 0) {
            continue;
        }

        execute_command(&command);
        num_arguments = 0;
        command.arguments[0] = NULL;
    }

    return 0;
}