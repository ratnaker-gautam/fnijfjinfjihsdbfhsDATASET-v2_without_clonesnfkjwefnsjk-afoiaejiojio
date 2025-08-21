//Gemma-7B DATASET v1.0 Category: System administration ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 256

int main()
{
    char cmd[MAX_CMD_LEN];
    pid_t pid;
    int status;
    struct stat sb;

    // Loop until the user enters a command or exits
    while (1)
    {
        // Print the prompt
        printf("$ ");

        // Get the user's command
        fgets(cmd, MAX_CMD_LEN, stdin);

        // Remove the newline character from the command
        cmd[strcspn(cmd, "\n")] = '\0';

        // Check if the command is a built-in command
        if (strcmp(cmd, "exit") == 0)
        {
            exit(0);
        }
        else if (strcmp(cmd, "help") == 0)
        {
            // Print a list of built-in commands
            printf("Available commands:\n");
            printf("  - exit\n");
            printf("  - help\n");
            printf("  - ls\n");
            printf("  - mkdir\n");
            printf("  - rm\n");
            printf("  - touch\n");
            printf("  - mv\n");
            printf("  - cp\n");
            continue;
        }
        else if (strcmp(cmd, "ls") == 0)
        {
            // List the files and directories in the current directory
            system("ls");
            continue;
        }
        else if (strcmp(cmd, "mkdir") == 0)
        {
            // Create a new directory
            system("mkdir");
            continue;
        }
        else if (strcmp(cmd, "rm") == 0)
        {
            // Remove a file or directory
            system("rm");
            continue;
        }
        else if (strcmp(cmd, "touch") == 0)
        {
            // Create a new file or update the modification time of an existing file
            system("touch");
            continue;
        }
        else if (strcmp(cmd, "mv") == 0)
        {
            // Move a file or directory
            system("mv");
            continue;
        }
        else if (strcmp(cmd, "cp") == 0)
        {
            // Copy a file or directory
            system("cp");
            continue;
        }

        // Fork the child process
        pid = fork();

        // If the fork was successful, the child process will continue here
        if (pid == 0)
        {
            // Execute the user's command
            execvp(cmd, cmd);

            // If the execvp call fails, print an error message
            perror("Error executing command");
            exit(1);
        }

        // Wait for the child process to complete
        wait(&status);

        // Print the output of the child process
        printf("%d\n", WEXITSTATUS(status));
    }

    return 0;
}