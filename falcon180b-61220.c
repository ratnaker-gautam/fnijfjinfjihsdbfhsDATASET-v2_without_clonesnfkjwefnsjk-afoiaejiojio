//Falcon-180B DATASET v1.0 Category: System administration ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10

typedef struct {
    char *command;
    char *arguments[MAX_ARGUMENTS];
    int argument_count;
    int exit_status;
} Command;

void execute_command(Command *command) {
    int i;
    pid_t pid;
    int status;

    if (command->argument_count == 0) {
        system(command->command);
        command->exit_status = 0;
        return;
    }

    for (i = 0; i < command->argument_count; i++) {
        char *arg = command->arguments[i];
        if (arg[0] == '$') {
            arg++;
            int value = atoi(arg);
            char value_str[20];
            sprintf(value_str, "%d", value);
            arg = value_str;
        }
        command->arguments[i] = arg;
    }

    pid = fork();
    if (pid == 0) {
        execvp(command->command, command->arguments);
        exit(1);
    } else if (pid < 0) {
        fprintf(stderr, "Failed to fork\n");
        command->exit_status = 1;
        return;
    } else {
        waitpid(pid, &status, 0);
        command->exit_status = WEXITSTATUS(status);
    }
}

void print_command(Command *command) {
    int i;

    printf("%s ", command->command);
    for (i = 0; i < command->argument_count; i++) {
        printf("%s ", command->arguments[i]);
    }
    printf("\n");
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    Command command;
    int i;

    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        strcpy(command.command, input);
        command.argument_count = 0;

        char *token = strtok(input, " ");
        while (token!= NULL) {
            if (command.argument_count >= MAX_ARGUMENTS) {
                fprintf(stderr, "Too many arguments\n");
                break;
            }
            strcpy(command.arguments[command.argument_count], token);
            command.argument_count++;
            token = strtok(NULL, " ");
        }

        if (command.command[0] == '\0') {
            continue;
        }

        execute_command(&command);
        print_command(&command);
    }

    return 0;
}