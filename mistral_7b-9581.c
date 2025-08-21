//MISTRAL-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <ctype.h>

#define MAX_LINE 256
#define MAX_TOKENS 64
#define DELIM " \t\r\n\a"

char **tokenize(char *line);
void exec_command(char **args);
void sigint_handler(int signum);

int main(int argc, char **argv)
{
    char line[MAX_LINE];
    char **tokens;
    char *line_ptr;
    int status;

    signal(SIGINT, sigint_handler);

    while (1) {
        printf("Shell> ");
        fgets(line, sizeof(line), stdin);
        line[strlen(line) - 1] = '\0'; // Remove newline character

        tokens = tokenize(line);

        if (strcmp(tokens[0], "exit") == 0) {
            break;
        }

        exec_command(tokens);
        free_tokens(tokens);
    }

    return 0;
}

char **tokenize(char *line)
{
    int i = 0;
    char **tokens = malloc(MAX_TOKENS * sizeof(char *));
    char *token = strtok(line, DELIM);

    while (token != NULL) {
        tokens[i] = strdup(token);
        i++;
        token = strtok(NULL, DELIM);
    }

    tokens[i] = NULL;
    return tokens;
}

void exec_command(char **args)
{
    pid_t pid;
    int status;

    pid = fork();

    if (pid < 0) { // Error occurred
        perror("Fork failed");
        return;
    } else if (pid == 0) { // Child process
        if (execvp(args[0], args) < 0) { // Error occurred
            perror("Command execution failed");
            exit(1);
        }
    } else { // Parent process
        wait(&status);
    }
}

void sigint_handler(int signum)
{
    printf("\nShell> ");
    fflush(stdout);
}

void free_tokens(char **tokens)
{
    for (int i = 0; tokens[i] != NULL; i++) {
        free(tokens[i]);
    }
    free(tokens);
}