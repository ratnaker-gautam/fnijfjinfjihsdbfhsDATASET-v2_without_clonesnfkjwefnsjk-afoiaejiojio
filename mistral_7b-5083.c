//MISTRAL-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_INPUT 1024
#define MAX_TOKENS 64
#define MAX_CMD_LEN 256

char **tokens;
int num_tokens;

void split_line(char *line) {
    char *token = strtok(line, " ");
    int i = 0;

    num_tokens = 0;
    tokens = (char **)malloc(MAX_TOKENS * sizeof(char *));

    while (token != NULL) {
        tokens[num_tokens++] = strdup(token);
        token = strtok(NULL, " ");
    }

    tokens[num_tokens] = NULL;
}

void execute_command() {
    pid_t pid;
    int status;
    int i;

    if (strcmp(tokens[0], "cd") == 0) {
        if (chdir(tokens[1]) != 0) {
            perror("Error changing directory");
        }
        return;
    }

    if (strcmp(tokens[0], "echo") == 0) {
        for (i = 1; tokens[i] != NULL; i++) {
            printf("%s ", tokens[i]);
        }
        printf("\n");
        return;
    }

    pid = fork();

    if (pid < 0) {
        perror("Error forking process");
        exit(1);
    } else if (pid > 0) {
        wait(&status);
    } else {
        if (execvp(tokens[0], tokens) < 0) {
            perror("Error executing command");
            exit(1);
        }
    }
}

int main() {
    char line[MAX_CMD_LEN];
    char *input;
    int read_bytes;

    while (1) {
        printf("myShell> ");
        bzero(line, MAX_CMD_LEN);

        read_bytes = read(0, line, MAX_CMD_LEN);

        if (read_bytes > 0) {
            line[read_bytes] = '\0';
            split_line(line);
            execute_command();
        }
    }

    return 0;
}