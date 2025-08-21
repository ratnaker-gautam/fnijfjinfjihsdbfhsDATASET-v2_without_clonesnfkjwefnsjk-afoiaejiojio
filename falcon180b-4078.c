//Falcon-180B DATASET v1.0 Category: System administration ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <dirent.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define PATH_MAX 1024

typedef struct {
    char *args[MAX_ARGUMENTS];
    int num_args;
} command_t;

void execute_command(command_t *command) {
    pid_t pid;
    int status;

    if (command->num_args == 0) {
        fprintf(stderr, "No command specified.\n");
        return;
    }

    pid = fork();
    if (pid == -1) {
        perror("fork");
        return;
    } else if (pid > 0) {
        waitpid(pid, &status, 0);
    } else {
        char *args[MAX_ARGUMENTS];
        int i;

        for (i = 0; i < command->num_args; i++) {
            args[i] = command->args[i];
        }
        args[i] = NULL;

        execvp(args[0], args);
        perror("execvp");
        exit(1);
    }
}

void parse_command(char *input, command_t *command) {
    char *token;
    int i = 0;

    command->num_args = 0;

    token = strtok(input, " ");
    while (token!= NULL) {
        if (i >= MAX_ARGUMENTS) {
            fprintf(stderr, "Too many arguments.\n");
            return;
        }
        command->args[i] = strdup(token);
        i++;
        token = strtok(NULL, " ");
    }
}

void print_prompt(char *prompt) {
    printf("%s", prompt);
}

int main(int argc, char *argv[]) {
    char input[MAX_COMMAND_LENGTH];
    command_t command;

    while (1) {
        print_prompt("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        parse_command(input, &command);
        execute_command(&command);
    }

    return 0;
}