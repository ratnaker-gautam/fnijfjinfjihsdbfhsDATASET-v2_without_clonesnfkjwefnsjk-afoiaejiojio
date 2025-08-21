//Falcon-180B DATASET v1.0 Category: System administration ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " "

int main(int argc, char *argv[])
{
    char input_buffer[MAX_COMMAND_LENGTH];
    char *command;
    pid_t pid;
    int status;

    printf("Welcome to the Artistic Shell!\n");
    while (1)
    {
        printf("> ");
        if (fgets(input_buffer, MAX_COMMAND_LENGTH, stdin) == NULL)
        {
            printf("Error: Input buffer overflow.\n");
            exit(1);
        }
        command = strtok(input_buffer, DELIM);

        if (command == NULL)
        {
            continue;
        }

        pid = fork();
        if (pid == -1)
        {
            printf("Error: Fork failed.\n");
            exit(1);
        }
        else if (pid == 0)
        {
            if (execvp(command, argv) == -1)
            {
                printf("Error: Command not found.\n");
                exit(1);
            }
        }
        else
        {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}