//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

typedef struct {
    char **args;
    int num_args;
} command_t;

command_t *parse_command(char *input) {
    int buf_size = 16;
    int num_args = 0;
    command_t *cmd = malloc(sizeof(command_t));
    cmd->num_args = 0;
    cmd->args = malloc(buf_size * sizeof(char *));

    char *token = strtok(input, DELIM);
    while (token!= NULL) {
        if (num_args >= buf_size) {
            buf_size += 16;
            cmd->args = realloc(cmd->args, buf_size * sizeof(char *));
        }
        cmd->args[num_args] = strdup(token);
        num_args++;
        token = strtok(NULL, DELIM);
    }
    cmd->num_args = num_args;
    return cmd;
}

void execute_command(command_t *cmd) {
    if (cmd->num_args == 0) {
        printf("Invalid command\n");
        return;
    }

    char *program = cmd->args[0];
    int status;
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return;
    } else if (pid == 0) {
        execvp(program, cmd->args);
        perror("execvp");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
    }
}

void loop(void) {
    char input[MAX_COMMAND_LENGTH];
    printf("> ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    command_t *cmd = parse_command(input);
    execute_command(cmd);
    free(cmd->args);
    free(cmd);
}

int main() {
    loop();
    return 0;
}