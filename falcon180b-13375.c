//Falcon-180B DATASET v1.0 Category: System administration ; Style: invasive
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 100
#define DELIM " \t\r\n\a"

int main()
{
    char command[MAX_COMMAND_LENGTH];
    char *arguments[MAX_ARGUMENTS];
    int argument_count = 0;
    pid_t child_pid;
    int status;

    while(1)
    {
        printf("> ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        char *token = strtok(command, DELIM);
        if(token == NULL)
        {
            continue;
        }

        arguments[argument_count++] = token;

        while((token = strtok(NULL, DELIM))!= NULL)
        {
            if(argument_count >= MAX_ARGUMENTS)
            {
                printf("Error: Too many arguments.\n");
                break;
            }

            arguments[argument_count++] = token;
        }

        if(argument_count == 0)
        {
            continue;
        }

        child_pid = fork();

        if(child_pid == -1)
        {
            printf("Error: Fork failed.\n");
            exit(1);
        }
        else if(child_pid == 0)
        {
            execvp(arguments[0], arguments);

            printf("Error: %s not found.\n", arguments[0]);
            exit(1);
        }
        else
        {
            waitpid(child_pid, &status, 0);
        }

        argument_count = 0;
    }

    return 0;
}