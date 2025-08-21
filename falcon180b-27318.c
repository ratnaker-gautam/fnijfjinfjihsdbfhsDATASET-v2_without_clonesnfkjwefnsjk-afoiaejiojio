//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

char **split_command(char *command);
pid_t fork();
int execute_command(char **args);
void print_prompt(char *username);

int main(int argc, char **argv) {
    char input[MAX_COMMAND_LENGTH];
    char *username = argv[0];

    print_prompt(username);

    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        char *command = strtok(input, DELIM);
        char *args[MAX_COMMAND_LENGTH / 2];

        if (command == NULL) {
            continue;
        }

        args[0] = command;
        args[1] = NULL;

        pid_t child_pid = fork();

        if (child_pid == 0) {
            execute_command(args);
            exit(0);
        } else if (child_pid < 0) {
            perror("fork");
        }
    }

    return 0;
}

char **split_command(char *command) {
    char **args = malloc(MAX_COMMAND_LENGTH / 2 * sizeof(char *));
    char *token = strtok(command, DELIM);
    int argc = 0;

    while (token!= NULL) {
        args[argc++] = token;
        token = strtok(NULL, DELIM);
    }

    args[argc] = NULL;

    return args;
}

pid_t fork() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
    }

    return pid;
}

int execute_command(char **args) {
    pid_t pid = fork();

    if (pid == 0) {
        if (args[0] == NULL) {
            return 1;
        }

        if (strcmp(args[0], "exit") == 0) {
            exit(0);
        } else {
            execvp(args[0], args);
            perror("execvp");
            exit(1);
        }
    } else if (pid < 0) {
        perror("fork");
    }

    waitpid(pid, NULL, 0);

    return 0;
}

void print_prompt(char *username) {
    printf("%s@Basic-Shell: ", username);
}