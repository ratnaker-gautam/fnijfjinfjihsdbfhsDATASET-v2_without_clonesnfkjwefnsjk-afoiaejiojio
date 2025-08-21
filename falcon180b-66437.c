//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_TOKENS 100
#define DELIM " \t\r\n\a"

// Function to split a line into tokens
char *split(char *line, char **tokens) {
    char *token = strtok(line, DELIM);
    int count = 0;
    while (token!= NULL) {
        tokens[count] = token;
        count++;
        token = strtok(NULL, DELIM);
    }
    tokens[count] = NULL;
    return line;
}

// Function to execute a command
void execute_command(char **tokens) {
    if (tokens[0] == NULL)
        return;

    pid_t pid;
    int status;

    if (strcmp(tokens[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(tokens[0], "cd") == 0) {
        if (tokens[1] == NULL) {
            fprintf(stderr, "Expected argument to \"cd\"\n");
        } else {
            if (chdir(tokens[1])!= 0) {
                perror("chdir");
            }
        }
    } else if (strcmp(tokens[0], "pwd") == 0) {
        char cwd[1024];
        if (getcwd(cwd, sizeof(cwd))!= NULL) {
            printf("%s\n", cwd);
        } else {
            perror("getcwd");
        }
    } else {
        pid = fork();

        if (pid == -1) {
            perror("fork");
        } else if (pid > 0) {
            waitpid(pid, &status, 0);
        } else {
            if (execvp(tokens[0], tokens) == -1) {
                perror("execvp");
            }
        }
    }
}

// Function to read and execute commands
void read_and_execute_commands(FILE *input) {
    char line[MAX_LINE_SIZE];
    char *tokens[MAX_TOKENS];

    while (fgets(line, MAX_LINE_SIZE, input)!= NULL) {
        split(line, tokens);
        execute_command(tokens);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s [input_file]\n", argv[0]);
        return 1;
    }

    FILE *input = fopen(argv[1], "r");

    if (input == NULL) {
        perror("fopen");
        return 1;
    }

    read_and_execute_commands(input);

    fclose(input);
    return 0;
}