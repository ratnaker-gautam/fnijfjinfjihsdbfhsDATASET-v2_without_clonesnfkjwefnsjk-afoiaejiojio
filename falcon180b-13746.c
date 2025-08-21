//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

char **split_command(char *command)
{
    int argc = 0;
    char **arguments = NULL;
    char *token = strtok(command, DELIM);

    while (token!= NULL) {
        arguments = realloc(arguments, sizeof(char *) * ++argc);
        arguments[argc - 1] = token;
        token = strtok(NULL, DELIM);
    }

    arguments[argc] = NULL;
    return arguments;
}

int execute_command(char **arguments)
{
    if (arguments[0] == NULL) {
        return 1;
    }

    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        if (execvp(arguments[0], arguments) == -1) {
            perror("execvp");
            return 1;
        }
    } else {
        wait(NULL);
    }

    return 0;
}

void loop(void)
{
    char input[MAX_COMMAND_LENGTH];
    printf("> ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    char **arguments = split_command(input);
    execute_command(arguments);

    for (int i = 0; arguments[i]!= NULL; i++) {
        free(arguments[i]);
    }
    free(arguments);
}

int main(void)
{
    loop();

    return 0;
}