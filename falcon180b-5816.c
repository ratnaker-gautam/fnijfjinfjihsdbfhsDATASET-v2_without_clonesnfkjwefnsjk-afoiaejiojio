//Falcon-180B DATASET v1.0 Category: System administration ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE_LENGTH 1000
#define MAX_COMMAND_LENGTH 100
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n"

char **split(char *str, char delimiter)
{
    int count = 0;
    char **tokens = malloc(MAX_ARGUMENTS * sizeof(char *));
    char *token = strtok(str, delimiter);

    while (token!= NULL)
    {
        tokens[count] = token;
        count++;
        token = strtok(NULL, delimiter);
    }

    tokens[count] = NULL;
    return tokens;
}

int main()
{
    char input[MAX_LINE_LENGTH];
    char *command = NULL;
    char *arguments[MAX_ARGUMENTS] = {0};
    pid_t pid;
    int status;

    while (1)
    {
        printf("> ");
        fgets(input, MAX_LINE_LENGTH, stdin);

        command = strtok(input, DELIM);

        if (command == NULL)
        {
            continue;
        }

        arguments[0] = strdup(command);
        int argc = split(input, DELIM) - arguments;

        if (argc == 0)
        {
            printf("Invalid command.\n");
            continue;
        }

        pid = fork();

        if (pid == -1)
        {
            printf("Fork failed.\n");
            exit(1);
        }
        else if (pid == 0)
        {
            execvp(arguments[0], arguments);
            exit(1);
        }
        else
        {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}