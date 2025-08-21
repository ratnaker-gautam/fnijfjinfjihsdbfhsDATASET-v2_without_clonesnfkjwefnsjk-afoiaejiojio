//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

char *builtins[] = {
    "cd",
    "exit",
    "help",
    "pwd"
};

int num_builtins() {
    return sizeof(builtins) / sizeof(char *);
}

int is_builtin(char *command) {
    int i;
    for (i = 0; i < num_builtins(); i++) {
        if (strcmp(command, builtins[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int execute_command(char **args) {
    pid_t pid;
    int status;

    if (args[0] == NULL) {
        fprintf(stderr, "Error: command not found\n");
        return 1;
    }

    if (is_builtin(args[0])) {
        switch (args[0][0]) {
            case 'c':
                if (args[1] == NULL) {
                    fprintf(stderr, "Error: directory not specified for cd\n");
                    return 1;
                }
                if (chdir(args[1])!= 0) {
                    perror("chdir");
                    return 1;
                }
                break;
            case 'e':
                exit(0);
                break;
            case 'h':
                help();
                break;
            case 'p':
                if (getcwd(stdout, MAX_COMMAND_LENGTH) == NULL) {
                    perror("getcwd");
                    return 1;
                }
                putchar('\n');
                break;
            default:
                fprintf(stderr, "Error: invalid builtin command\n");
                return 1;
        }
    } else {
        pid = fork();

        if (pid == -1) {
            perror("fork");
            return 1;
        } else if (pid == 0) {
            execvp(args[0], args);
            fprintf(stderr, "Error: %s not found\n", args[0]);
            exit(1);
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}

int parse_command(char *command, char ***args) {
    char *token;
    int argc = 0;

    *args = malloc(MAX_ARGUMENTS * sizeof(char *));

    token = strtok(command, DELIM);
    while (token!= NULL) {
        (*args)[argc] = token;
        argc++;

        if (argc >= MAX_ARGUMENTS) {
            fprintf(stderr, "Error: too many arguments\n");
            return 1;
        }

        token = strtok(NULL, DELIM);
    }

    (*args)[argc] = NULL;

    return 0;
}

void help() {
    printf("Usage: %s [command]\n", "sh");
    printf("Valid commands:\n");
    printf("  cd directory\n");
    printf("  exit\n");
    printf("  help\n");
    printf("  pwd\n");
}

int main(int argc, char *argv[]) {
    char *command;
    char **args;

    if (argc < 2) {
        fprintf(stderr, "Error: command not specified\n");
        return 1;
    }

    command = argv[1];
    parse_command(command, &args);
    execute_command(args);

    return 0;
}