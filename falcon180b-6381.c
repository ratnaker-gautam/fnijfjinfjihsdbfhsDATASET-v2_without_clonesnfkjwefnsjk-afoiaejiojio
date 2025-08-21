//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMANDS 100
#define MAX_COMMAND_LENGTH 100
#define DELIM " "

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int fd;
} command_t;

void execute_command(command_t *cmd) {
    pid_t pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Error forking process\n");
        exit(1);
    } else if (pid == 0) {
        dup2(cmd->fd, 0);
        close(cmd->fd);
        execlp(cmd->command, cmd->command, NULL);
        fprintf(stderr, "Error executing command '%s'\n", cmd->command);
        exit(1);
    } else {
        waitpid(pid, NULL, 0);
    }
}

int main(int argc, char **argv) {
    int num_commands = 0;
    command_t commands[MAX_COMMANDS];

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <boot_script>\n", argv[0]);
        return 1;
    }

    FILE *script = fopen(argv[1], "r");

    if (script == NULL) {
        fprintf(stderr, "Error opening script file\n");
        return 1;
    }

    char line[MAX_COMMAND_LENGTH];

    while (fgets(line, MAX_COMMAND_LENGTH, script)!= NULL) {
        char *token = strtok(line, DELIM);
        if (token == NULL) {
            continue;
        }

        if (num_commands >= MAX_COMMANDS) {
            fprintf(stderr, "Maximum number of commands exceeded\n");
            return 1;
        }

        commands[num_commands].fd = -1;
        strcpy(commands[num_commands].command, token);
        num_commands++;
    }

    fclose(script);

    for (int i = 0; i < num_commands; i++) {
        commands[i].fd = open(commands[i].command, O_RDONLY);

        if (commands[i].fd == -1) {
            fprintf(stderr, "Error opening command '%s'\n", commands[i].command);
            return 1;
        }
    }

    for (int i = 0; i < num_commands; i++) {
        execute_command(&commands[i]);
    }

    return 0;
}