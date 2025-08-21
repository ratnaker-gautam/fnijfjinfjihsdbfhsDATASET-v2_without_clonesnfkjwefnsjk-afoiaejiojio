//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: optimized
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<unistd.h>
#include<sys/wait.h>

#define MAX_COMMAND_LENGTH 4096
#define MAX_ARGUMENTS 1024
#define DELIM " \t\r\n\a"

char **split_string(char *string);
pid_t launch_shell(char **arguments);
char *read_line(FILE *stream);

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *arguments[MAX_ARGUMENTS];
    pid_t child_pid;

    while(1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if(input[0] == '\n')
            continue;

        arguments[0] = strtok(input, DELIM);

        if(arguments[0] == NULL) {
            printf("Error: Empty command.\n");
            continue;
        }

        if(strcmp(arguments[0], "exit") == 0)
            break;

        child_pid = launch_shell(arguments);

        if(child_pid == -1) {
            printf("Error: Failed to launch shell.\n");
            continue;
        }

        waitpid(child_pid, NULL, 0);
    }

    return 0;
}

char **split_string(char *string) {
    int count = 0;
    char *token;
    char **tokens = malloc(MAX_ARGUMENTS * sizeof(char*));

    token = strtok(string, DELIM);

    while(token!= NULL) {
        tokens[count] = token;
        count++;
        token = strtok(NULL, DELIM);
    }

    tokens[count] = NULL;

    return tokens;
}

pid_t launch_shell(char **arguments) {
    pid_t child_pid;

    child_pid = fork();

    if(child_pid == -1) {
        perror("fork");
        return -1;
    } else if(child_pid == 0) {
        execvp(arguments[0], arguments);
        perror("execvp");
        exit(1);
    }

    return child_pid;
}

char *read_line(FILE *stream) {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    getline(&line, &len, stream);

    if(line == NULL) {
        if(ferror(stream)) {
            perror("getline");
        }
    }

    return line;
}