//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 256

int main()
{
    char cmd[MAX_CMD_LEN];

    while (1)
    {
        // Print shell prompt
        printf("$ ");

        // Get user input
        fgets(cmd, MAX_CMD_LEN, stdin);

        // Remove newline character from command
        cmd[strcspn(cmd, "\n")] = '\0';

        // Check if command is built-in
        if (strcmp(cmd, "exit") == 0)
        {
            exit(0);
        }
        else if (strcmp(cmd, "help") == 0)
        {
            printf("Available commands:\n");
            printf("  exit: Exit the shell\n");
            printf("  help: Display this help message\n");
        }
        else
        {
            // Fork and exec
            pid_t pid = fork();

            if (pid == 0)
            {
                execvp(cmd, cmd);
            }
            else
            {
                wait(NULL);
            }
        }
    }

    return 0;
}