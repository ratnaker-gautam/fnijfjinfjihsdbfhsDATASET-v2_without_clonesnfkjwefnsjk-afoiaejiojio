//MISTRAL-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_CMD_SIZE 1024
#define MAX_TOKENS 64
#define MAX_INPUT 256
#define DELIM " \t\r\n\a"

typedef struct token {
    char *token;
    int type;
} token_t;

void signal_handler(int signo) {
    if (signo == SIGINT) {
        printf("\n");
        reset_shell();
    }
}

int main(int argc, char *argv[]) {
    char line[MAX_INPUT];
    char **tokens;
    int i, status;
    pid_t pid;
    signal(SIGINT, signal_handler);

    while (1) {
        printf("$ ");
        fgets(line, MAX_INPUT, stdin);
        line[strlen(line) - 1] = '\0';

        if (strcmp(line, "exit") == 0) {
            break;
        }

        tokens = (char **)calloc(MAX_TOKENS, sizeof(char *));
        char *token = strtok(line, DELIM);
        int token_index = 0;

        while (token != NULL) {
            tokens[token_index++] = strdup(token);
            token = strtok(NULL, DELIM);
        }

        tokens[token_index] = NULL;

        if (strcmp(tokens[0], "cd") == 0) {
            if (chdir(tokens[1]) != 0) {
                perror("Error changing directory");
            }
            continue;
        }

        if (strcmp(tokens[0], "echo") == 0) {
            for (i = 1; tokens[i] != NULL; i++) {
                printf("%s ", tokens[i]);
            }
            printf("\n");
            continue;
        }

        pid = fork();

        if (pid == -1) {
            perror("Error forking process");
            free_tokens(tokens);
            continue;
        }

        if (pid == 0) {
            execvp(tokens[0], tokens);
            perror("Error executing command");
            exit(1);
        }

        waitpid(pid, &status, 0);
    }

    free_tokens(tokens);
    return 0;
}

void free_tokens(char **tokens) {
    for (int i = 0; tokens[i] != NULL; i++) {
        free(tokens[i]);
    }
    free(tokens);
}

void reset_shell() {
    signal(SIGINT, signal_handler);
    printf("\n$ ");
    fflush(stdout);
}