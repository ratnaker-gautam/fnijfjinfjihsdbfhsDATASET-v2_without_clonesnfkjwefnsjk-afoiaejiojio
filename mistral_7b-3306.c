//MISTRAL-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_NUM_OF_ARGS 64
#define MAX_CMD_LEN 256

int main(int argc, char *argv[])
{
    char input[MAX_INPUT_SIZE];
    char **args, **tokens;
    pid_t pid;
    int status;

    while (1) {
        printf("MyShell> ");
        fgets(input, MAX_INPUT_SIZE, stdin);
        input[strlen(input) - 1] = '\0';
        args = malloc(MAX_NUM_OF_ARGS * sizeof(char *));
        tokens = strtok(input, " ");

        int i = 0;
        while (tokens != NULL) {
            args[i] = tokens;
            i++;
            if (i >= MAX_NUM_OF_ARGS) {
                printf("Error: Too many arguments\n");
                free_args(args);
                return 1;
            }
            tokens = strtok(NULL, " ");
        }
        args[i] = NULL;

        pid = fork();
        if (pid < 0) {
            perror("Error: Fork failed");
            free_args(args);
            return 1;
        } else if (pid > 0) {
            wait(&status);
        } else {
            if (execvp(args[0], args) < 0) {
                perror("Error: Execution failed");
                _exit(1);
            }
        }

        free_args(args);
    }

    return 0;
}

void free_args(char **args)
{
    for (int i = 0; args[i] != NULL; i++) {
        free(args[i]);
    }
    free(args);
}