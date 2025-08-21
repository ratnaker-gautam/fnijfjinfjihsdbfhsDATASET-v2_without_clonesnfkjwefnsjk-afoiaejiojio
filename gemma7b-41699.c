//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main()
{
    pid_t pid;
    char buff[1024];

    // Open a pipe for communication
    int fd[2];
    pipe(fd);

    // Create a child process
    pid = fork();

    // If the child process is created successfully
    if (pid == 0)
    {
        // Close the read end of the pipe
        close(fd[0]);

        // Write a message to the pipe
        printf("Hello from the child process!\n");
        write(fd[1], "Hello from the child process!", 26);

        // Exit the child process
        exit(0);
    }
    // If the child process is not created successfully
    else if (pid > 0)
    {
        // Close the write end of the pipe
        close(fd[1]);

        // Read a message from the pipe
        read(fd[0], buff, 1024);

        // Print the message
        printf("Message from the child process: %s\n", buff);

        // Wait for the child process to complete
        wait(NULL);
    }
    // If there is an error
    else
    {
        printf("Error creating the child process.\n");
    }

    return 0;
}