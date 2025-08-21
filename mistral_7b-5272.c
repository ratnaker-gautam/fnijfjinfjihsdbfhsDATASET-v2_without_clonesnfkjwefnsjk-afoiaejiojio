//MISTRAL-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_TOKENS 64
#define MAX_COMMAND_LEN 256

void parse_command(char *command_line, char **args) {
    char *token;
    int i = 0;

    token = strtok(command_line, " ");
    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;
}

int main() {
    char command_line[MAX_COMMAND_LEN];
    char *args[MAX_TOKENS];
    int status;

    while (1) {
        printf("MyShell> ");
        bzero(command_line, MAX_COMMAND_LEN);
        fgets(command_line, MAX_COMMAND_LEN, stdin);
        command_line[strlen(command_line)] = '\0';

        if (strcmp(command_line, "exit") == 0) {
            break;
        }

        parse_command(command_line, args);

        pid_t pid = fork();
        if (pid < 0) {
            perror("Error forking process");
            continue;
        }

        if (pid > 0) {
            wait(&status);
        } else {
            if (execvp(args[0], args) < 0) {
                perror("Error executing command");
                exit(1);
            }
        }
    }

    return 0;
}