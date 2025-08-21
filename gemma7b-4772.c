//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CMD_LEN 256

int main()
{
    char cmd[MAX_CMD_LEN];
    char **argv;
    int argc;

    while (1)
    {
        // Print prompt
        printf("$ ");

        // Get command line input
        fgets(cmd, MAX_CMD_LEN, stdin);

        // Parse command line
        argc = parse_cmd(cmd, &argv);

        // Execute command
        if (argc > 0)
        {
            execvp(argv[0], argv);
        }

        // Print error message
        printf("Error: command not found.\n");
    }

    return 0;
}

int parse_cmd(char *cmd, char **argv)
{
    int argc = 0;
    char **tmp_argv = NULL;
    char *token = strtok(cmd, " ");

    // Tokenize the command line
    while (token)
    {
        tmp_argv = realloc(argv, (argc + 1) * sizeof(char *));
        argv = tmp_argv;
        argv[argc++] = token;
        token = strtok(NULL, " ");
    }

    return argc;
}