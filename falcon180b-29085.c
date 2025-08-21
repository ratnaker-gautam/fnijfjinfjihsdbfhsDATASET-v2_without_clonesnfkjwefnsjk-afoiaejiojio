//Falcon-180B DATASET v1.0 Category: System administration ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

typedef struct {
    char **arguments;
    int argument_count;
} command_t;

void execute_command(command_t *command) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        if (command->argument_count > 0) {
            execvp(command->arguments[0], command->arguments);
        } else {
            fprintf(stderr, "No command specified.\n");
        }
        exit(1);
    } else {
        waitpid(pid, &status, 0);
    }
}

void parse_command(char *input, command_t *command) {
    char *token;
    int i = 0;

    token = strtok(input, DELIM);
    while (token!= NULL && i < MAX_ARGUMENTS) {
        command->arguments[i] = token;
        i++;
        token = strtok(NULL, DELIM);
    }
    command->argument_count = i;
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    command_t command;

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        parse_command(input, &command);

        if (command.argument_count == 0) {
            continue;
        }

        execute_command(&command);
    }

    return 0;
}