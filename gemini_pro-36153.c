//GEMINI-pro DATASET v1.0 Category: System administration ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

int main()
{
    // Create a pipe
    int fd[2];
    if (pipe(fd) == -1)
    {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid == -1)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0)
    {
        // Child process
        // Close the read end of the pipe
        close(fd[0]);

        // Redirect standard output to the write end of the pipe
        dup2(fd[1], STDOUT_FILENO);

        // Execute the command
        execlp("ls", "ls", "-l", NULL);

        // If execlp fails, print an error message and exit
        perror("execlp");
        exit(EXIT_FAILURE);
    }
    else
    {
        // Parent process
        // Close the write end of the pipe
        close(fd[1]);

        // Read from the read end of the pipe
        char buffer[1024];
        while (read(fd[0], buffer, sizeof(buffer)) > 0)
        {
            // Write the data to standard output
            write(STDOUT_FILENO, buffer, strlen(buffer));
        }

        // Wait for the child process to finish
        int status;
        waitpid(pid, &status, 0);

        // If the child process exited with an error, print an error message
        if (WEXITSTATUS(status) != EXIT_SUCCESS)
        {
            fprintf(stderr, "Child process exited with error %d\n", WEXITSTATUS(status));
        }
    }

    return EXIT_SUCCESS;
}