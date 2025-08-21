//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

typedef struct command {
    char *name;
    int (*func)(char **);
} command_t;

int execute_command(char **args);
int cd_command(char **args);
int pwd_command(char **args);
int exit_command(char **args);

command_t commands[] = {
    {"cd", cd_command},
    {"pwd", pwd_command},
    {"exit", exit_command},
    {NULL, NULL}
};

int main(int argc, char **argv) {
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        char *token = strtok(input, DELIM);
        if (token == NULL)
            continue;
        command_t *cmd = commands;
        while (cmd->name!= NULL) {
            if (strcmp(token, cmd->name) == 0) {
                int status = cmd->func(argv + 1);
                if (status!= 0)
                    return status;
                break;
            }
            cmd++;
        }
    }
    return 0;
}

int execute_command(char **args) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid > 0) {
        int status;
        waitpid(pid, &status, 0);
        return status;
    } else {
        if (execvp(args[0], args) == -1) {
            perror("execvp");
            return 1;
        }
    }
    return 0;
}

int cd_command(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "Usage: cd [directory]\n");
        return 1;
    }
    if (chdir(args[1]) == -1) {
        perror("chdir");
        return 1;
    }
    return 0;
}

int pwd_command(char **args) {
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) == NULL) {
        perror("getcwd");
        return 1;
    }
    printf("%s\n", cwd);
    return 0;
}

int exit_command(char **args) {
    return args[1]!= NULL? atoi(args[1]) : 0;
}