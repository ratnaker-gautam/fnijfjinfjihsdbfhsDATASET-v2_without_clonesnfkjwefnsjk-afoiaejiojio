//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"
#define TOKEN_LENGTH 64

// Function to split a string into tokens
char *tokenize(char *str) {
    char *token = strtok(str, DELIM);
    while (token!= NULL) {
        printf("%s ", token);
        token = strtok(NULL, DELIM);
    }
    printf("\n");
    return str;
}

// Function to execute a command
int execute_command(char **args) {
    pid_t pid;
    int status;

    if (args[0] == NULL) {
        return 1;
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            perror("execvp");
            return 1;
        }
    } else {
        waitpid(pid, &status, WUNTRACED);
    }

    return 0;
}

// Main function
int main() {
    char input[MAX_COMMAND_LENGTH];
    char *args[MAX_COMMAND_LENGTH / TOKEN_LENGTH];

    printf("Surreal Shell\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        tokenize(input);

        int argc = 0;
        char *argv[MAX_COMMAND_LENGTH / TOKEN_LENGTH];
        char *token = strtok(input, DELIM);
        while (token!= NULL) {
            argv[argc++] = token;
            token = strtok(NULL, DELIM);
        }
        argv[argc] = NULL;

        if (argc == 0) {
            continue;
        }

        for (int i = 0; i < argc; i++) {
            args[i] = argv[i];
        }

        execute_command(args);
    }

    return 0;
}