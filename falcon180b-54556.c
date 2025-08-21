//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

// Function to split a string using delimiter
char **split_string(char *str) {
    int count = 0;
    char **tokens = NULL;
    char *token = strtok(str, DELIM);

    while (token!= NULL) {
        count++;
        tokens = realloc(tokens, sizeof(char *) * count);
        tokens[count - 1] = token;
        token = strtok(NULL, DELIM);
    }

    tokens[count - 1] = NULL;
    return tokens;
}

// Function to execute a command and wait for it to finish
int execute_command(char **args) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
        return status;
    }
}

// Function to handle a single command
void handle_command(char **args) {
    if (args[0] == NULL)
        return;

    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    } else {
        int status = execute_command(args);

        if (WIFEXITED(status)) {
            printf("%d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Killed by signal %d\n", WTERMSIG(status));
        } else {
            printf("Unknown error\n");
        }
    }
}

// Function to read a line from standard input
char *read_line(void) {
    char *line = NULL;
    ssize_t bufsize = 0;
    getline(&line, &bufsize, stdin);
    return line;
}

// Main function
int main(void) {
    char *line;
    char **args;

    while (1) {
        printf("> ");
        line = read_line();

        if (line == NULL)
            break;

        args = split_string(line);
        handle_command(args);
        free(line);
    }

    return 0;
}