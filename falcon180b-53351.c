//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <ctype.h>

#define MAX_COMMANDS 1024
#define DELIM " \t\r\n\a"

char **split_string(char *string);
int execute_command(char **args);

int main() {
    char input[1024];
    char **args;

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        add_history(input);

        args = split_string(input);
        execute_command(args);
    }

    return 0;
}

char **split_string(char *string) {
    int bufsize = 0, i = 0;
    char **tokens = malloc(sizeof(char *));
    char delimiter[2] = " ";

    if (string[0] == '~') {
        tokens[0] = strdup(getenv("HOME"));
        bufsize = strlen(tokens[0]) + 1;
        i++;
    }

    while (i < strlen(string)) {
        if (string[i] == '\\') {
            i++;
            if (i >= strlen(string)) {
                tokens[bufsize] = strdup("\\");
                bufsize++;
            } else {
                tokens[bufsize] = strdup(&string[i]);
                bufsize++;
                i++;
            }
        } else if (string[i] == delimiter[0]) {
            tokens[bufsize] = strdup(&string[i]);
            bufsize++;
            i++;
        } else {
            tokens[bufsize] = strdup(&string[i]);
            bufsize++;
            i++;
        }
    }

    tokens[bufsize] = NULL;
    return tokens;
}

int execute_command(char **args) {
    pid_t pid;
    int status;

    if (args[0] == NULL)
        return 1;

    if (strcmp(args[0], "exit") == 0)
        return 1;

    pid = fork();

    if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            perror("Error");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }

    return 0;
}

void add_history(char *input) {
    FILE *fp;
    char history_file[1024];

    sprintf(history_file, "%s/.history", getenv("HOME"));

    fp = fopen(history_file, "a");

    if (fp!= NULL) {
        fprintf(fp, "%s\n", input);
        fclose(fp);
    }
}