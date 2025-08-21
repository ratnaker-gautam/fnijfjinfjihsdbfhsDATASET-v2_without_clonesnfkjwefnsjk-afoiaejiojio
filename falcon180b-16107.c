//Falcon-180B DATASET v1.0 Category: System administration ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024

int main()
{
    char command[MAX_COMMAND_LENGTH];
    pid_t pid;
    int status;

    while (1)
    {
        printf("Enter a command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strlen(command) == 0)
        {
            continue;
        }

        pid = fork();

        if (pid == -1)
        {
            perror("fork");
            exit(1);
        }
        else if (pid == 0)
        {
            char *args[3];
            args[0] = "sh";
            args[1] = "-c";
            args[2] = command;

            execvp("sh", args);

            perror("execvp");
            exit(1);
        }
        else
        {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}