//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

typedef struct {
    char **args;
    int argc;
} command_t;

void execute_command(command_t *cmd) {
    pid_t pid;
    int status;

    if (cmd->argc == 0) {
        fprintf(stderr, "No command specified.\n");
        return;
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(1);
    } else if (pid > 0) {
        waitpid(pid, &status, 0);
    } else {
        if (execvp(cmd->args[0], cmd->args) == -1) {
            perror("execvp");
            exit(1);
        }
    }
}

char *read_line(FILE *fp) {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    if ((read = getline(&line, &len, fp)) == -1) {
        if (ferror(fp)) {
            perror("getline");
        }
        exit(1);
    }

    if (line[read - 1] == '\n') {
        line[--read] = '\0';
    }

    return line;
}

void loop(FILE *fp) {
    char *line;
    command_t cmd;

    while ((line = read_line(fp))!= NULL) {
        cmd.argc = 0;
        cmd.args = NULL;

        char *token = strtok(line, DELIM);
        while (token!= NULL) {
            cmd.args = realloc(cmd.args, sizeof(char *) * (cmd.argc + 1));
            cmd.args[cmd.argc++] = token;
            token = strtok(NULL, DELIM);
        }

        execute_command(&cmd);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s [file]\n", argv[0]);
        return 1;
    }

    FILE *fp;
    if ((fp = fopen(argv[1], "r")) == NULL) {
        perror(argv[1]);
        return 1;
    }

    loop(fp);

    if (ferror(fp)) {
        perror("fclose");
        return 1;
    }

    return 0;
}