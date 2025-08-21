//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"
#define MAX_ARGUMENTS 100

char **split(char *str, char delimiter);
int execute_command(char **args);

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *command;
    char **arguments;

    printf("Welcome to the Basic Unix-like Shell!\n");

    while(1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        command = strtok(input, DELIM);

        if(command == NULL) {
            continue;
        }

        arguments = split(command, DELIM);
        execute_command(arguments);
    }

    return 0;
}

char **split(char *str, char delimiter) {
    char **tokens;
    char *token;
    int count = 0;

    token = strtok(str, delimiter);
    while(token!= NULL) {
        count++;
        tokens = realloc(tokens, sizeof(char *) * count);
        tokens[count - 1] = token;
        token = strtok(NULL, delimiter);
    }
    tokens[count - 1] = NULL;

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
        if(args[1]!= NULL) {
            if(chdir(args[1])!= 0) {
                perror("chdir");
            }
        } else {
            printf("Usage: cd [directory]\n");
        }
    } else if(strcmp(args[0], "pwd") == 0) {
        char cwd[1024];
        if(getcwd(cwd, sizeof(cwd))!= NULL) {
            printf("%s\n", cwd);
        } else {
            perror("getcwd");
        }
    } else {
        pid = fork();

        if(pid == -1) {
            perror("fork");
        } else if(pid == 0) {
            if(execvp(args[0], args) == -1) {
                perror("execvp");
            }
        } else {
            waitpid(pid, &status, WUNTRACED);
        }
    }

    return 0;
}