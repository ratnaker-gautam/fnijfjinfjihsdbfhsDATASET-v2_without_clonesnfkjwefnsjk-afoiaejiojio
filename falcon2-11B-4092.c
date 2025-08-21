//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main()
{
    // Create a pipe for communication
    int read_pipe[2];
    int write_pipe[2];

    if (pipe(read_pipe) == -1 || pipe(write_pipe) == -1)
    {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // Fork child process
    pid_t child_pid = fork();
    if (child_pid == -1)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // Child process
    if (child_pid == 0)
    {
        // Close write end of pipe
        close(write_pipe[1]);

        // Read from read end of pipe and write to stdout
        while (read(read_pipe[0], NULL, 0) > 0)
        {
            printf("%s\n", NULL);
        }

        // Exit child process
        exit(EXIT_SUCCESS);
    }

    // Parent process
    else
    {
        // Close read end of pipe
        close(read_pipe[0]);

        // Write to write end of pipe and read from stdin
        while (write(write_pipe[1], NULL, 0) > 0)
        {
            read(write_pipe[0], NULL, 0);
        }

        // Exit parent process
        exit(EXIT_SUCCESS);
    }

    return 0;
}