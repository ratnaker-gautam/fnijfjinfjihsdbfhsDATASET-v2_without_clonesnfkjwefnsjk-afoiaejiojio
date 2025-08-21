//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 255

char prompt[] = "**R&J Shell:** $ ";

int main()
{
    char cmd[MAX_CMD_LEN];
    char **args;
    int i = 0;

    // Loop until the user enters "exit"
    while (strcmp(cmd, "exit") != 0)
    {
        // Get the user input
        printf("%s", prompt);
        fgets(cmd, MAX_CMD_LEN, stdin);

        // Split the command into arguments
        args = malloc(MAX_CMD_LEN * sizeof(char *));
        i = 0;
        while (cmd[i] != '\0')
        {
            args[i] = malloc(MAX_CMD_LEN * sizeof(char));
            strcpy(args[i], "");
            i++;
        }
        args[i] = NULL;

        // Execute the command
        execute_command(args);

        // Free the memory allocated for arguments
        for (i = 0; args[i] != NULL; i++)
        {
            free(args[i]);
        }
        free(args);
    }

    return 0;
}

void execute_command(char **args)
{
    // Check if the command is a built-in command
    if (strcmp(args[0], "help") == 0)
    {
        print_help();
    }
    else if (strcmp(args[0], "history") == 0)
    {
        print_history();
    }
    else if (strcmp(args[0], "quit") == 0)
    {
        quit();
    }
    else
    {
        // Execute the command using the system() function
        system(args[0]);
    }
}

void print_help()
{
    printf("Available commands:\n");
    printf("help:\tPrints this help message.\n");
    printf("history:\tPrints the previous commands.\n");
    printf("quit:\tQuits the shell.\n");
}

void print_history()
{
    // Print the previous commands
}

void quit()
{
    // Exit the shell
    exit(0);
}