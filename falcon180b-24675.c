//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"
#define TRUE 1
#define FALSE 0

char **split_string(char *string);
int execute_command(char **args);

int main() {
    char input[MAX_COMMAND_LENGTH];
    char **args;
    int status;

    printf("Welcome to the Excited Shell!\n");
    while(1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        args = split_string(input);
        status = execute_command(args);

        if(status == 1) {
            printf("Command not found.\n");
        } else if(status == 127) {
            printf("Command not found or permission denied.\n");
        }
    }

    return 0;
}

char **split_string(char *string) {
    int count = 0;
    char **tokens;
    char *token;

    tokens = malloc(1024 * sizeof(char *));

    token = strtok(string, DELIM);
    while(token!= NULL) {
        tokens[count] = token;
        count++;
        token = strtok(NULL, DELIM);
    }
    tokens[count] = NULL;

    return tokens;
}

int execute_command(char **args) {
    pid_t pid;
    int status;

    if(args[0] == NULL) {
        return 1;
    }

    if(strcmp(args[0], "exit") == 0) {
        return 0;
    } else if(strcmp(args[0], "cd") == 0) {
        if(args[1] == NULL) {
            printf("Expected argument to \"cd\"\n");
            return 1;
        }
        if(chdir(args[1])!= 0) {
            perror("chdir");
            return 127;
        }
    } else {
        pid = fork();

        if(pid == -1) {
            perror("fork");
            return 127;
        } else if(pid == 0) {
            execvp(args[0], args);
            perror("execvp");
            exit(EXIT_FAILURE);
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}