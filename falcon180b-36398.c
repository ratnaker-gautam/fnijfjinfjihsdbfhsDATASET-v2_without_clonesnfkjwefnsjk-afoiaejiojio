//Falcon-180B DATASET v1.0 Category: System administration ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

typedef struct {
    char **args;
    int num_args;
} Command;

void split_command(char *command, Command *cmd) {
    cmd->num_args = 0;
    char *token = strtok(command, DELIM);
    while (token!= NULL) {
        cmd->args[cmd->num_args] = token;
        cmd->num_args++;
        token = strtok(NULL, DELIM);
    }
}

int execute_command(Command cmd) {
    pid_t pid;
    int status;

    if (cmd.num_args == 0) {
        fprintf(stderr, "No command specified.\n");
        return 1;
    }

    pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        if (execvp(cmd.args[0], cmd.args) == -1) {
            perror("execvp");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);
        } else {
            return 1;
        }
    }
}

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_COMMAND_LENGTH];
    Command cmd;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
        split_command(line, &cmd);
        execute_command(cmd);
    }

    fclose(fp);
    return 0;
}