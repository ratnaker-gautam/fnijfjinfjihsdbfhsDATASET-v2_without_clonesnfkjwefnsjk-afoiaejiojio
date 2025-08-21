//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_COMMAND_LENGTH 100
#define MAX_ARGUMENTS 10

// Function prototypes
char* read_line(FILE* input);
char** split_line(char* line);
int execute_command(char** args);

int main() {
    char* line = NULL;
    size_t line_capacity = 0;
    FILE* input = stdin;

    while (fgets(line, MAX_LINE_LENGTH, input)!= NULL) {
        char** args = split_line(line);
        int status = execute_command(args);

        if (status == 1) {
            printf("Exit with status 1\n");
            break;
        }
    }

    free(line);
    return 0;
}

// Read a line from the input file
char* read_line(FILE* input) {
    char* line = NULL;
    size_t line_capacity = 0;

    getline(&line, &line_capacity, input);
    line[strcspn(line, "\n")] = '\0';

    return line;
}

// Split a line into an array of strings
char** split_line(char* line) {
    int count = 0;
    char* token = strtok(line, " ");

    while (token!= NULL) {
        count++;
        token = strtok(NULL, " ");
    }

    char** args = malloc(count * sizeof(char*));
    count = 0;

    token = strtok(line, " ");
    while (token!= NULL) {
        args[count] = strdup(token);
        count++;
        token = strtok(NULL, " ");
    }

    args[count] = NULL;
    return args;
}

// Execute a command and return its exit status
int execute_command(char** args) {
    if (args[0] == NULL) {
        return 1;
    }

    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            perror("execvp");
            exit(1);
        }
    } else {
        int status;
        waitpid(pid, &status, 0);

        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);
        } else {
            return 1;
        }
    }
}