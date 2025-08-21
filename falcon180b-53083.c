//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <sys/resource.h>

int main()
{
    pid_t child_pid;
    int status;
    struct rusage usage;

    // Create a child process
    child_pid = fork();

    if (child_pid == -1)
    {
        perror("fork");
        exit(1);
    }
    else if (child_pid == 0)
    {
        // Child process
        while (1)
        {
            // Do some CPU-intensive task here
            for (int i = 0; i < 1000000; i++)
            {
                for (int j = 0; j < 1000000; j++)
                {
                    int k = i * j;
                }
            }
        }

        exit(0);
    }
    else
    {
        // Parent process
        while (1)
        {
            // Get the CPU usage of the child process
            if (wait4(child_pid, &status, WUNTRACED | WCONTINUED, &usage) == -1)
            {
                perror("wait4");
                exit(1);
            }

            // Print the CPU usage
            printf("CPU usage: %.2f%%\n", 100.0 * (double)usage.ru_utime.tv_sec + (double)usage.ru_utime.tv_usec / 1000000.0);

            sleep(1);
        }
    }

    return 0;
}