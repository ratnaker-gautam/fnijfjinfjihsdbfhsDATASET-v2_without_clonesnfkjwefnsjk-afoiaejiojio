//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"
#define BUFFER_SIZE 1024

char **split_string(char *str) {
    int buf_size = BUFFER_SIZE, position = 0;
    char *token;
    char **tokens = malloc(sizeof(char *) * (MAX_COMMAND_LENGTH + 1));

    if(tokens == NULL) {
        printf("Memory error\n");
        exit(1);
    }

    tokens[MAX_COMMAND_LENGTH] = NULL;

    char *delim = strdup(DELIM);

    while((token = strtok_r(str, delim, &position))!= NULL) {
        tokens[position] = strdup(token);
        str = NULL;
    }

    free(delim);
    return tokens;
}

int execute_command(char **args) {
    pid_t pid;
    int status;

    if(args[0] == NULL) {
        printf("Command not found\n");
        return 1;
    }

    pid = fork();

    if(pid == -1) {
        printf("Fork failed\n");
        return 1;
    } else if(pid == 0) {
        if(execvp(args[0], args) == -1) {
            printf("Command not found\n");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }

    return 0;
}

int main() {
    char input_buffer[BUFFER_SIZE];
    char **args;

    printf("Welcome to the Basic Unix-like Shell!\n");

    while(1) {
        printf("> ");
        fgets(input_buffer, BUFFER_SIZE, stdin);
        args = split_string(input_buffer);

        if(args[0] == NULL) {
            continue;
        }

        execute_command(args);
    }

    return 0;
}