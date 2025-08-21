//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE 256
#define MAX_TOKEN 100

void tokenize(char *line, char **tokens, int *num_tokens) {
    char *token = strtok(line, " ");
    int i = 0;
    while (token != NULL) {
        tokens[i] = token;
        i++;
        token = strtok(NULL, " ");
        if (i >= *num_tokens) {
            *num_tokens = i + 1;
            tokens = realloc(tokens, (*num_tokens + 1) * sizeof(char*));
        }
    }
    tokens[i] = NULL;
}

void parse_command(char **tokens) {
    if (strcmp(tokens[0], "echo") == 0) {
        int i;
        for (i = 1; tokens[i] != NULL; i++) {
            printf("%s ", tokens[i]);
        }
        printf("\n");
    } else if (strcmp(tokens[0], "cd") == 0) {
        if (tokens[1] == NULL) {
            fprintf(stderr, "Expected directory name\n");
            exit(1);
        }
        if (chdir(tokens[1]) != 0) {
            perror("Error changing directory\n");
            exit(1);
        }
    } else if (strcmp(tokens[0], "cat") == 0) {
        int fd;
        if (tokens[1] == NULL) {
            fprintf(stderr, "Expected file name\n");
            exit(1);
        }
        fd = open(tokens[1], O_RDONLY);
        if (fd < 0) {
            perror("Error opening file\n");
            exit(1);
        }
        char buffer[MAX_LINE];
        ssize_t bytes_read;
        while ((bytes_read = read(fd, buffer, MAX_LINE)) > 0) {
            printf("%s", buffer);
        }
        close(fd);
    } else {
        fprintf(stderr, "Unknown command: %s\n", tokens[0]);
        exit(1);
    }
}

int main() {
    char line[MAX_LINE];
    char *tokens[MAX_TOKEN];
    int num_tokens;

    while (1) {
        printf("Shell> ");
        fgets(line, MAX_LINE, stdin);
        line[strcspn(line, "\n")] = '\0';
        tokenize(line, tokens, &num_tokens);
        if (strcmp(tokens[0], "exit") == 0) {
            break;
        }
        parse_command(tokens);
    }

    return 0;
}