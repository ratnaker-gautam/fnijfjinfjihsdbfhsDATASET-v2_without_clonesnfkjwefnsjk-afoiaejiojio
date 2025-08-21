//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 1024

int main()
{
    char cmd[MAX_CMD_LEN];
    char **args;
    int argc;

    printf("Surrealist Shell v1.0\n");
    printf("Type 'help' for more information.\n");

    while (1)
    {
        printf("$ ");
        fgets(cmd, MAX_CMD_LEN, stdin);

        // Parse the command line
        args = NULL;
        argc = 0;
        tokenize(cmd, &args, &argc);

        // Check if the command is valid
        if (strcmp(args[0], "help") == 0)
        {
            help();
        }
        else if (strcmp(args[0], "exit") == 0)
        {
            exit(0);
        }
        else
        {
            printf("Unknown command.\n");
        }

        // Free the memory allocated for args
        free(args);
    }

    return 0;
}

void help()
{
    printf("Surrealist Shell v1.0 commands:\n");
    printf("help: Displays this help message.\n");
    printf("exit: Exit the shell.\n");
}

void tokenize(char *cmd, char **args, int *argc)
{
    char *p = strtok(cmd, " ");
    while (p)
    {
        *args++ = p;
        *argc++ = 1;
        p = strtok(NULL, " ");
    }
}