//Gemma-7B DATASET v1.0 Category: System administration ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 256

char cmd[MAX_CMD_LEN];

int main()
{
    // Configure system commands
    char *commands[] = {"ls", "pwd", "date", "whoami", "exit"};
    int num_commands = 5;

    // Get the user command
    printf("Enter a command: ");
    fgets(cmd, MAX_CMD_LEN, stdin);

    // Check if the command is valid
    int i;
    for (i = 0; i < num_commands; i++)
    {
        if (strcmp(cmd, commands[i]) == 0)
        {
            // Execute the command
            switch (i)
            {
                case 0:
                    system("ls");
                    break;
                case 1:
                    system("pwd");
                    break;
                case 2:
                    system("date");
                    break;
                case 3:
                    system("whoami");
                    break;
                case 4:
                    exit(0);
                    break;
            }
        }
    }

    // Invalid command
    printf("Error: Command not found.\n");

    return 0;
}