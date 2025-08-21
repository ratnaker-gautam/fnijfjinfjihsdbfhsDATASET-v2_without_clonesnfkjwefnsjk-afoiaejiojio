//MISTRAL-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>

#define MAX_CMD_LENGTH 1024
#define MAX_NUM_CMDS 128
#define DELIM " \t\r\n\a"

char *cmds[MAX_NUM_CMDS];
int num_cmds = 0;

void parse_command(char *line) {
    char *token = strtok(line, DELIM);
    int i = 0;

    if (token == NULL) {
        return;
    }

    if (num_cmds >= MAX_NUM_CMDS) {
        fprintf(stderr, "Too many commands\n");
        exit(1);
    }

    cmds[num_cmds] = malloc(strlen(token) + 1);
    strcpy(cmds[num_cmds], token);
    num_cmds++;

    while ((token = strtok(NULL, DELIM)) != NULL) {
        cmds[num_cmds] = malloc(strlen(token) + 1);
        strcpy(cmds[num_cmds], token);
        num_cmds++;
    }
}

void execute_command() {
    pid_t pid;
    int i, status;

    pid = fork();

    if (pid < 0) {
        perror("Fork Failed");
        exit(1);
    } else if (pid > 0) {
        wait(&status);
    } else {
        for (i = 0; i < num_cmds; i++) {
            if (execvp(cmds[i], cmds + i) < 0) {
                perror("Command Execution Failed");
                exit(1);
            }
        }
        exit(0);
    }
}

void process_input() {
    char line[MAX_CMD_LENGTH];
    char *line_ptr;

    while (1) {
        printf("> ");
        fgets(line, MAX_CMD_LENGTH, stdin);
        line_ptr = strchr(line, '\n');
        if (line_ptr != NULL) {
            *line_ptr = '\0';
        }
        parse_command(line);
        if (num_cmds > 0) {
            execute_command();
            num_cmds = 0;
        }
    }
}

int main() {
    umask(0);

    if (chdir("/") < 0) {
        perror("Chdir Failed");
        exit(1);
    }

    process_input();

    return 0;
}