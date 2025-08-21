//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    char command[MAX_BUFFER_SIZE] = "";
    int i = 0;
    int state = 0;

    while (1)
    {
        // Eat all the garbage
        while (buffer[i] != '\0' && buffer[i] != '\n')
        {
            i++;
        }

        // Extract the command
        memcpy(command, buffer, i);
        command[i] = '\0';

        // Validate the command
        if (strcmp(command, "help") == 0)
        {
            printf("Available commands: help, exit\n");
        }
        else if (strcmp(command, "exit") == 0)
        {
            exit(0);
        }
        else
        {
            printf("Invalid command.\n");
        }

        // Clear the buffer
        memset(buffer, '\0', MAX_BUFFER_SIZE);

        // Get the next command
        printf("Enter command: ");
        fgets(buffer, MAX_BUFFER_SIZE, stdin);

        // Increment the index
        i = 0;
    }
}