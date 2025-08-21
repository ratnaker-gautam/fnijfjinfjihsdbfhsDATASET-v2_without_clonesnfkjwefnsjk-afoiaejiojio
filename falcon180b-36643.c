//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

char **split_string(char *string) {
    int count = 0;
    char **tokens = malloc(MAX_ARGUMENTS * sizeof(char *));
    char *token = strtok(string, DELIM);

    while (token!= NULL) {
        tokens[count] = token;
        count++;
        token = strtok(NULL, DELIM);
    }

    tokens[count] = NULL;
    return tokens;
}

int execute_command(char **arguments) {
    pid_t pid;
    int status;

    if (arguments[0] == NULL) {
        fprintf(stderr, "Error: No command specified.\n");
        return 1;
    }

    pid = fork();

    if (pid == 0) {
        execlp(arguments[0], arguments[0], NULL);
        fprintf(stderr, "Error: %s not found.\n", arguments[0]);
        exit(1);
    } else if (pid < 0) {
        fprintf(stderr, "Error: Failed to fork.\n");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);
        } else {
            fprintf(stderr, "Error: Command terminated abnormally.\n");
            return 1;
        }
    }
}

void loop(void) {
    char input[MAX_COMMAND_LENGTH];
    char **arguments;

    printf("> ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    arguments = split_string(input);
    execute_command(arguments);

    free(arguments);
}

int main(void) {
    loop();

    return 0;
}