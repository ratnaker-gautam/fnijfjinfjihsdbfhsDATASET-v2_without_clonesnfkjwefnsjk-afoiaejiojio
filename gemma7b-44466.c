//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char *cmd;

    printf("Welcome to the Neon Temple Shell!\n");
    printf("Type 'help' for more information.\n");

    while (1)
    {
        // Get the user input
        printf("$ ");
        cmd = fgets(buffer, MAX_BUFFER_SIZE, stdin);

        // Check if the user wants to exit
        if (strcmp(cmd, "exit") == 0)
        {
            printf("Leaving the Neon Temple Shell...\n");
            exit(0);
        }

        // Check if the user wants to get help
        else if (strcmp(cmd, "help") == 0)
        {
            printf("Available commands:\n");
            printf("help\n");
            printf("exit\n");
            printf("echo [message]\n");
            printf("cd [directory]\n");
        }

        // Echo the user input
        else if (strcmp(cmd, "echo") == 0)
        {
            char *msg = strtok(cmd, " ");
            printf("%s\n", msg);
        }

        // Change directory
        else if (strcmp(cmd, "cd") == 0)
        {
            char *dir = strtok(cmd, " ");
            if (chdir(dir) != 0)
            {
                perror("Error changing directory");
            }
        }

        // Other commands
        else
        {
            printf("Unknown command. Please try 'help' for more information.\n");
        }
    }

    return 0;
}