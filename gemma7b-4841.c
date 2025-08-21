//Gemma-7B DATASET v1.0 Category: System administration ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_CMD_LEN 1024

int main()
{
    char cmd[MAX_CMD_LEN] = "";
    int i = 0;

    // Start a loop to read commands until the user enters "quit"
    while (strcmp(cmd, "quit") != 0)
    {
        // Print a prompt
        printf("$ ");

        // Read the command
        fgets(cmd, MAX_CMD_LEN, stdin);

        // Increment the command length
        i++;

        // Check if the command is valid
        if (valid_command(cmd))
        {
            // Execute the command
            execute_command(cmd);
        }
        else
        {
            // Print an error message
            printf("Error: Invalid command.\n");
        }
    }

    // Print a farewell message
    printf("Goodbye!\n");

    return 0;
}

int valid_command(char *cmd)
{
    // Check if the command is too long
    if (strlen(cmd) >= MAX_CMD_LEN)
    {
        return 0;
    }

    // Check if the command is a keyword
    if (strcmp(cmd, "quit") == 0)
    {
        return 1;
    }

    // Otherwise, return 0
    return 0;
}

void execute_command(char *cmd)
{
    // Check if the command is a system command
    if (system(cmd) == 0)
    {
        // Print the output of the command
        printf("%s\n", cmd);
    }
    else
    {
        // Print an error message
        printf("Error: Command not found.\n");
    }
}