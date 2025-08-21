//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 80
#define DELIM " \t\r\n\a"

char **split_string(char *string) {
    int bufsize = 0, words = 0;
    char **tokens = NULL;
    char *token;
    char delim[strlen(DELIM)];
    strcpy(delim, DELIM);

    token = strtok(string, delim);
    while (token!= NULL) {
        words++;
        bufsize += strlen(token) + 1;
        token = strtok(NULL, delim);
    }

    tokens = malloc(sizeof(char *) * (words + 1));
    if (tokens == NULL) {
        printf("Error: memory allocation failed.\n");
        exit(1);
    }

    token = strtok(string, delim);
    int i = 0;
    while (token!= NULL) {
        tokens[i] = malloc(sizeof(char) * (strlen(token) + 1));
        if (tokens[i] == NULL) {
            printf("Error: memory allocation failed.\n");
            exit(1);
        }
        strcpy(tokens[i], token);
        i++;
        token = strtok(NULL, delim);
    }
    tokens[i] = NULL;

    return tokens;
}

int execute_command(char **tokens) {
    pid_t pid;
    int status;

    if (tokens[0] == NULL)
        return 1;

    if (strcmp(tokens[0], "exit") == 0)
        return 0;

    pid = fork();

    if (pid == -1) {
        printf("Error: fork failed.\n");
        return 1;
    } else if (pid == 0) {
        if (execvp(tokens[0], tokens) == -1) {
            printf("Error: %s not found.\n", tokens[0]);
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }

    return 0;
}

void loop(void) {
    char input[MAX_COMMAND_LENGTH];
    char **tokens;

    printf("Enter command: ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    tokens = split_string(input);
    execute_command(tokens);
    free(tokens);
}

int main(void) {
    loop();
    return 0;
}