//GEMINI-pro DATASET v1.0 Category: System administration ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main()
{
    // Create a child process
    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork failed");
        return EXIT_FAILURE;
    }
    else if (pid == 0)
    {
        // Child process
        printf("Child process: my PID is %d\n", getpid());
        printf("Child process: my parent's PID is %d\n", getppid());

        // Sleep for 10 seconds
        sleep(10);

        // Exit the child process
        exit(EXIT_SUCCESS);
    }
    else
    {
        // Parent process
        printf("Parent process: my PID is %d\n", getpid());
        printf("Parent process: my child's PID is %d\n", pid);

        // Wait for the child process to exit
        int status;
        waitpid(pid, &status, 0);

        if (WIFEXITED(status))
        {
            printf("Child process exited with status %d\n", WEXITSTATUS(status));
        }
        else
        {
            printf("Child process terminated abnormally\n");
        }
    }

    return EXIT_SUCCESS;
}