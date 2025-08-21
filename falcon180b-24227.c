//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

char **split_command(char *command);
void execute_command(char **args);
char *read_line(FILE *stream);

int main(void) {
    char input_buffer[MAX_COMMAND_LENGTH];
    char **args;
    FILE *fin;

    fin = stdin;
    printf("Unix-like Shell\n");
    printf("Type 'exit' to quit\n");

    while (fgets(input_buffer, MAX_COMMAND_LENGTH, fin)!= NULL) {
        args = split_command(input_buffer);
        execute_command(args);
        free(args);
    }

    return 0;
}

char **split_command(char *command) {
    int argc = 0;
    char **args = NULL;
    char *token;

    token = strtok(command, DELIM);
    while (token!= NULL) {
        argc++;
        args = realloc(args, sizeof(char *) * argc);
        args[argc - 1] = token;
        token = strtok(NULL, DELIM);
    }
    args[argc] = NULL;

    return args;
}

void execute_command(char **args) {
    if (args[0] == NULL)
        return;

    if (strcmp(args[0], "exit") == 0) {
        printf("Exiting...\n");
        exit(0);
    } else if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            printf("Usage: cd [directory]\n");
        } else {
            if (chdir(args[1])!= 0) {
                perror("chdir");
            }
        }
    } else {
        pid_t pid;
        int status;

        pid = fork();
        if (pid == -1) {
            perror("fork");
        } else if (pid == 0) {
            if (execvp(args[0], args) == -1) {
                perror("execvp");
            }
            exit(EXIT_FAILURE);
        } else {
            waitpid(pid, &status, 0);
        }
    }
}

char *read_line(FILE *stream) {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    getline(&line, &len, stream);

    return line;
}