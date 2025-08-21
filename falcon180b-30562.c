//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

char *builtin_str[] = {
    "cd",
    "pwd",
    "exit"
};

int num_builtins() {
    return sizeof(builtin_str) / sizeof(char *);
}

int is_builtin(char *token) {
    int i;

    for (i = 0; i < num_builtins(); i++) {
        if (strcmp(token, builtin_str[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

int launch_shell() {
    char input[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGUMENTS];
    int num_args;
    pid_t pid;
    int status;

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        num_args = 0;
        args[num_args] = strtok(input, DELIM);

        while (args[num_args]!= NULL) {
            num_args++;
            args[num_args] = strtok(NULL, DELIM);
        }

        if (is_builtin(args[0])) {
            switch (args[0][0]) {
                case 'c':
                    if (num_args!= 2) {
                        printf("Usage: %s [directory]\n", args[0]);
                    } else {
                        if (chdir(args[1])!= 0) {
                            perror("chdir");
                        }
                    }
                    break;
                case 'p':
                    printf("Current directory: %s\n", getcwd(NULL, 0));
                    break;
                case 'e':
                    return 0;
                default:
                    printf("Invalid command: %s\n", args[0]);
            }
        } else {
            pid = fork();

            if (pid == -1) {
                perror("fork");
            } else if (pid == 0) {
                execvp(args[0], args);
                perror("execvp");
                exit(1);
            } else {
                waitpid(pid, &status, 0);
            }
        }
    }

    return 0;
}

int main() {
    return launch_shell();
}