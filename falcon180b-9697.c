//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

char **split_line(char *line);
void execute_command(char **args);
void loop(char *prompt);

int main(void) {
    char input[MAX_COMMAND_LENGTH];
    char *prompt = "unix-shell> ";

    loop(prompt);

    return 0;
}

char **split_line(char *line) {
    int bufsize = 0, words = 0;
    char **tokens = NULL;
    char *token;

    token = strtok(line, DELIM);
    while (token!= NULL) {
        words++;
        bufsize += strlen(token) + 1;
        token = strtok(NULL, DELIM);
    }

    tokens = malloc(sizeof(char *) * (words + 1));
    if (tokens == NULL) {
        fprintf(stderr, "Memory error\n");
        exit(1);
    }

    token = strtok(line, DELIM);
    int i = 0;
    while (token!= NULL) {
        tokens[i] = malloc(sizeof(char) * (strlen(token) + 1));
        if (tokens[i] == NULL) {
            fprintf(stderr, "Memory error\n");
            exit(1);
        }
        strcpy(tokens[i], token);
        i++;
        token = strtok(NULL, DELIM);
    }
    tokens[i] = NULL;

    return tokens;
}

void execute_command(char **args) {
    pid_t pid;
    int status;

    if (args[0] == NULL) {
        return;
    }

    pid = fork();
    if (pid == -1) {
        fprintf(stderr, "Fork error\n");
        exit(1);
    } else if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            fprintf(stderr, "Execute error for %s: %s\n", args[0], strerror(errno));
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }
}

void loop(char *prompt) {
    char input[MAX_COMMAND_LENGTH];
    char **args;

    printf("%s", prompt);
    fgets(input, MAX_COMMAND_LENGTH, stdin);
    args = split_line(input);

    execute_command(args);

    free(args);
}