//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100
#define DELIM " \t\n\r\a"

typedef struct {
    char **args;
    int argc;
} Command;

char *get_next_token(char *line) {
    char *token = strtok(line, DELIM);
    while (token!= NULL) {
        line = NULL;
        token = strtok(line, DELIM);
    }
    return token;
}

void execute_command(Command *command) {
    pid_t pid;
    int status;

    if (command->argc == 0) {
        fprintf(stderr, "No command specified.\n");
        return;
    }

    pid = fork();
    if (pid == -1) {
        perror("fork");
        return;
    } else if (pid == 0) {
        if (execvp(command->args[0], command->args) == -1) {
            perror("execvp");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }
}

int main() {
    char input[MAX_LINE_LENGTH];
    Command command;
    memset(&command, 0, sizeof(command));

    while (1) {
        printf("> ");
        fgets(input, MAX_LINE_LENGTH, stdin);

        char *token = get_next_token(input);
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "exit") == 0) {
            break;
        } else {
            int i = 0;
            while (i < command.argc && command.args[i]!= NULL) {
                free(command.args[i]);
                i++;
            }
            command.argc = 0;

            token = strtok(NULL, DELIM);
            while (token!= NULL) {
                command.args[command.argc++] = strdup(token);
                token = strtok(NULL, DELIM);
            }
            execute_command(&command);
        }
    }

    return 0;
}