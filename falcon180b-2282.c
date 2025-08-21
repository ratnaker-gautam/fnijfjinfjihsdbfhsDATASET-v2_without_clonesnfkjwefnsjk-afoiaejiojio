//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

char **split_string(char *string);
void execute_command(char **args);
char *read_line(void);

int main(void) {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *command;

    while (1) {
        printf("> ");
        if (fgets(input_buffer, MAX_COMMAND_LENGTH, stdin) == NULL) {
            fprintf(stderr, "Error reading input.\n");
            exit(1);
        }

        command = strtok(input_buffer, DELIM);
        if (command == NULL) {
            continue;
        }

        char **args = split_string(command);
        execute_command(args);
    }

    return 0;
}

char **split_string(char *string) {
    int argc = 0;
    char **argv = NULL;
    char *token;

    token = strtok(string, DELIM);
    while (token!= NULL) {
        argc++;
        argv = realloc(argv, sizeof(char *) * argc);
        argv[argc - 1] = token;
        token = strtok(NULL, DELIM);
    }
    argv[argc] = NULL;

    return argv;
}

void execute_command(char **args) {
    if (args[0] == NULL) {
        return;
    }

    pid_t pid;
    int status;

    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "Expected argument to \"cd\" command.\n");
        } else {
            if (chdir(args[1])!= 0) {
                perror("chdir");
            }
        }
    } else {
        pid = fork();

        if (pid == -1) {
            fprintf(stderr, "Fork failed.\n");
        } else if (pid > 0) {
            waitpid(pid, &status, 0);
        } else {
            if (execvp(args[0], args) == -1) {
                fprintf(stderr, "Command not found.\n");
            }
        }
    }
}

char *read_line(void) {
    char *line = NULL;
    size_t capacity = 0;
    ssize_t bytes_read;

    getline(&line, &capacity, stdin);
    if (line == NULL) {
        fprintf(stderr, "Error reading input.\n");
        exit(1);
    }

    return line;
}