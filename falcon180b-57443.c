//Falcon-180B DATASET v1.0 Category: System administration ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

int main()
{
    pid_t child_pid;
    int fd[2];
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    // Create a pipe for communication between parent and child
    if (pipe(fd) == -1)
    {
        fprintf(stderr, "Error creating pipe\n");
        return 1;
    }

    // Fork a child process
    child_pid = fork();

    if (child_pid == -1)
    {
        fprintf(stderr, "Error forking child process\n");
        return 1;
    }
    else if (child_pid == 0)
    {
        // Child process
        close(fd[0]); // Close reading end of pipe
        dup2(fd[1], STDOUT_FILENO); // Duplicate writing end of pipe to stdout
        close(fd[1]); // Close writing end of pipe

        // Execute ls command and send output to pipe
        execlp("ls", "ls", NULL);

        // If execlp returns, there was an error
        fprintf(stderr, "Error executing command\n");
        return 1;
    }
    else
    {
        // Parent process
        close(fd[1]); // Close writing end of pipe
        while ((bytes_read = read(fd[0], buffer, BUFFER_SIZE)) > 0)
        {
            buffer[bytes_read] = '\0';
            printf("%s", buffer);
        }

        // Wait for child process to finish
        wait(NULL);
    }

    return 0;
}