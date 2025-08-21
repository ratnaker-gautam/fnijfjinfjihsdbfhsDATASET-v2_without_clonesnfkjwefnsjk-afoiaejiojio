//Falcon-180B DATASET v1.0 Category: System administration ; Style: configurable
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<unistd.h>
#include<errno.h>
#include<sys/wait.h>
#include<signal.h>

int main()
{
    int num_processes = 5;
    int i;
    pid_t child_pid;

    // Create child processes
    for (i = 0; i < num_processes; i++)
    {
        child_pid = fork();

        if (child_pid == 0)
        {
            printf("Child process %d started\n", i+1);
            sleep(2);
            printf("Child process %d completed\n", i+1);
            exit(0);
        }
        else if (child_pid < 0)
        {
            printf("Fork failed\n");
            exit(1);
        }
        else
        {
            printf("Parent process created child process %d\n", i+1);
        }
    }

    // Wait for all child processes to complete
    for (i = 0; i < num_processes; i++)
    {
        waitpid(0, NULL, 0);
    }

    printf("All child processes completed\n");

    return 0;
}