//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>

#define MAX_LINE_SIZE 80
#define DELIM " \t\r\n\a"
#define TOKEN_SIZE 64

char **split_line(char *line);
int execute_command(char **tokens);
void loop(char *prompt);

int main(int argc, char *argv[]) {
    char *line = NULL;
    size_t line_size = 0;
    loop("> ");
    return EXIT_SUCCESS;
}

char **split_line(char *line) {
    char **tokens = NULL;
    int num_tokens = 0;
    char *token = strtok(line, DELIM);
    while (token!= NULL) {
        num_tokens++;
        char *copy = strdup(token);
        tokens = realloc(tokens, sizeof(char *) * num_tokens);
        tokens[num_tokens - 1] = copy;
        token = strtok(NULL, DELIM);
    }
    tokens[num_tokens] = NULL;
    return tokens;
}

int execute_command(char **tokens) {
    pid_t pid;
    int status;
    if (tokens[0] == NULL) {
        return 1;
    }
    if (strcmp(tokens[0], "exit") == 0) {
        return 0;
    }
    pid = fork();
    if (pid == 0) {
        if (execvp(tokens[0], tokens) == -1) {
            fprintf(stderr, "Error: %s\n", strerror(errno));
            exit(EXIT_FAILURE);
        }
    } else if (pid < 0) {
        fprintf(stderr, "Error: %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    } else {
        waitpid(pid, &status, 0);
    }
    return 0;
}

void loop(char *prompt) {
    char *line = NULL;
    size_t line_size = 0;
    while (1) {
        printf("%s", prompt);
        getline(&line, &line_size, stdin);
        if (line == NULL) {
            exit(EXIT_FAILURE);
        }
        char **tokens = split_line(line);
        int result = execute_command(tokens);
        if (result == 0) {
            break;
        }
        free(line);
        line = NULL;
        line_size = 0;
    }
}