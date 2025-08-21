//Gemma-7B DATASET v1.0 Category: System administration ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 255

int main()
{
    char cmd[MAX_CMD_LEN];
    char **argv;
    int argc;
    int i;

    printf("Welcome to the C System Administration Shell!\n");
    printf("Please enter a command: ");

    fgets(cmd, MAX_CMD_LEN, stdin);

    // Parse the command line arguments
    argc = parse_cmd(cmd, &argv);

    // Execute the command
    if (argc > 0)
    {
        for (i = 0; i < argc; i++)
        {
            printf("argv[%d] = %s\n", i, argv[i]);
        }

        execute_command(argv, argc);
    }
    else
    {
        printf("Invalid command.\n");
    }

    return 0;
}

int parse_cmd(char *cmd, char **argv)
{
    int argc = 0;
    char *ptr = strtok(cmd, " ");

    while (ptr)
    {
        argv[argc++] = ptr;
        ptr = strtok(NULL, " ");
    }

    return argc;
}

void execute_command(char **argv, int argc)
{
    // Check if the command is valid
    if (!valid_command(argv[0]))
    {
        printf("Invalid command.\n");
        return;
    }

    // Execute the command
    system(argv[0]);
}

int valid_command(char *command)
{
    // List of valid commands
    char *valid_commands[] = {"ls", "pwd", "cp", "mv", "rm", "echo"};

    for (int i = 0; i < sizeof(valid_commands) / sizeof(char *); i++)
    {
        if (strcmp(command, valid_commands[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}