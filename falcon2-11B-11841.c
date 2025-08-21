//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    pid_t pid;
    int status;
    int i;

    if (argc!= 2)
    {
        fprintf(stderr, "Usage: %s <command>\n", argv[0]);
        exit(1);
    }

    pid = fork();
    if (pid == 0)
    {
        // Child process
        // Execute the given command
        execvp(argv[1], &argv[1]);
    }
    else if (pid < 0)
    {
        fprintf(stderr, "Error: Failed to fork process\n");
        exit(1);
    }
    else
    {
        // Parent process
        // Wait for the child process to finish
        for (i = 0; i < 3; i++)
        {
            waitpid(pid, &status, 0);
        }

        if (WIFEXITED(status))
        {
            printf("Child process exited with status %d\n", WEXITSTATUS(status));
        }
        else if (WIFSIGNALED(status))
        {
            printf("Child process terminated due to signal %d\n", WTERMSIG(status));
        }
        else
        {
            printf("Child process terminated due to unknown reason\n");
        }
    }

    return 0;
}