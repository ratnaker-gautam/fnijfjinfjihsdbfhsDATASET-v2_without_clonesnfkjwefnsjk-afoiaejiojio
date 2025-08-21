//Gemma-7B DATASET v1.0 Category: System administration ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 255

int main()
{
    char cmd[MAX_CMD_LEN];
    char **argv;
    int argc;

    puts("Welcome to the C System Administration Shell!");
    puts("Please enter a command:");

    fgets(cmd, MAX_CMD_LEN, stdin);

    // Parse the command line arguments
    argc = parse_command_line(cmd, &argv);

    // Check if the command is valid
    if (argc < 1)
    {
        printf("Invalid command.\n");
        return 1;
    }

    // Execute the command
    execute_command(argv, argc);

    return 0;
}

int parse_command_line(char *cmd, char **argv)
{
    char *ptr = strchr(cmd, ' ');
    int argc = 0;

    // Tokenize the command line arguments
    if (ptr)
    {
        *argv = malloc((ptr - cmd) * sizeof(char *));
        argv = (char **)argv;
        for (int i = 0; i < ptr - cmd; i++)
        {
            argv[i] = strdup(cmd + i + 1);
        }
        argc = ptr - cmd;
    }
    else
    {
        *argv = NULL;
    }

    return argc;
}

void execute_command(char **argv, int argc)
{
    // Check if the command is a built-in command
    if (strcmp(argv[0], "help") == 0)
    {
        print_help();
    }
    else if (strcmp(argv[0], "exit") == 0)
    {
        exit(0);
    }
    else
    {
        // Execute the command as a subprocess
        system(argv[0]);
    }
}

void print_help()
{
    printf("Available commands:\n");
    printf("  help: Display this help message.\n");
    printf("  exit: Exit the shell.\n");
}