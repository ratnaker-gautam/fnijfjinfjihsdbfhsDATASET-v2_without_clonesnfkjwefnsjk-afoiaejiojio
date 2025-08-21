//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"
#define PATH ":/bin:/usr/bin"

char **split_command(char *command);
int execute_command(char **args);
char *read_line(void);

int main(void) {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *command;
    char **args;
    int status;

    printf("Welcome to the Medieval Shell!\n");
    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);
        command = strtok(input_buffer, DELIM);

        if (command == NULL)
            continue;

        args = split_command(command);
        status = execute_command(args);

        if (status == 1)
            printf("Command not found.\n");
    }

    return 0;
}

char **split_command(char *command) {
    int argc = 0;
    int len = strlen(command);
    char **args = malloc((argc + 1) * sizeof(char *));
    char *token;

    args[argc] = NULL;

    token = strtok(command, DELIM);
    while (token!= NULL) {
        args[argc++] = token;
        token = strtok(NULL, DELIM);
    }

    return args;
}

int execute_command(char **args) {
    pid_t pid;
    int status;

    if (args[0] == NULL)
        return 1;

    if (strcmp(args[0], "exit") == 0) {
        return 0;
    } else if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "Usage: cd [directory]\n");
        } else {
            if (chdir(args[1])!= 0) {
                perror("chdir");
            }
        }
    } else {
        pid = fork();

        if (pid == -1) {
            perror("fork");
        } else if (pid == 0) {
            if (execvp(args[0], args) == -1) {
                perror("execvp");
            }
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}

char *read_line(void) {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    getline(&line, &len, stdin);
    return line;
}