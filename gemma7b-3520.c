//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main()
{
    pid_t pid;
    int status;
    char buff[1024];

    // Create a pipe for communication between parent and child
    int pipefd[2];
    pipe(pipefd);

    // Fork the child process
    pid = fork();

    // If the child process is created successfully
    if (pid == 0)
    {
        // Close the read end of the pipe
        close(pipefd[0]);

        // Write the process ID and status to the pipe
        sprintf(buff, "PID: %d, Status: %d", getpid(), WEXITSTATUS(status));
        write(pipefd[1], buff, sizeof(buff));

        // Exit the child process
        exit(0);
    }

    // If the child process is not created successfully
    else if (pid > 0)
    {
        // Close the write end of the pipe
        close(pipefd[1]);

        // Read the process ID and status from the pipe
        read(pipefd[0], buff, sizeof(buff));

        // Print the process ID and status
        printf("Process ID: %s, Status: %s\n", buff);

        // Wait for the child process to complete
        wait(NULL);
    }

    return 0;
}