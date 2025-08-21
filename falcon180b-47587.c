//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

char **split_string(char *string, int *argc);
char *trim_string(char *string);
int execute_command(char **argv);

int main() {
    char input[MAX_COMMAND_LENGTH];
    char **argv;
    int argc;

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        argv = split_string(input, &argc);
        if (argc == 0)
            continue;

        execute_command(argv);
    }

    return 0;
}

char **split_string(char *string, int *argc) {
    char *token;
    char **tokens = malloc(MAX_ARGUMENTS * sizeof(char *));
    int count = 0;

    token = strtok(string, DELIM);
    while (token!= NULL) {
        tokens[count] = trim_string(token);
        count++;
        token = strtok(NULL, DELIM);
    }

    tokens[count] = NULL;
    *argc = count;

    return tokens;
}

char *trim_string(char *string) {
    char *end;

    end = string + strlen(string) - 1;
    while (isspace(*end))
        end--;
    *(end + 1) = '\0';

    return string;
}

int execute_command(char **argv) {
    pid_t pid;
    int status;

    if (strcmp(argv[0], "exit") == 0) {
        return 0;
    } else if (strcmp(argv[0], "cd") == 0) {
        if (chdir(argv[1])!= 0) {
            perror("chdir");
        }
    } else if (strcmp(argv[0], "pwd") == 0) {
        char cwd[1024];
        getcwd(cwd, sizeof(cwd));
        printf("%s\n", cwd);
    } else {
        pid = fork();

        if (pid == 0) {
            execvp(argv[0], argv);
            perror("execvp");
            exit(1);
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 1;
}