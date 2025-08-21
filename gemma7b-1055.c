//Gemma-7B DATASET v1.0 Category: System administration ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

int main()
{
    char buffer[BUFFER_SIZE];

    // Create a pipe for communication between parent and child
    int pipefd[2];
    pipe(pipefd);

    // Fork the child process
    pid_t pid = fork();

    // If the child process is created successfully
    if (pid == 0)
    {
        // Close the read end of the pipe
        close(pipefd[0]);

        // Read data from the parent process
        read(pipefd[1], buffer, BUFFER_SIZE);

        // Print the data received from the parent
        printf("Child: Received data: %s\n", buffer);

        // Exit the child process
        exit(0);
    }
    // If the child process is not created successfully
    else if (pid > 0)
    {
        // Close the write end of the pipe
        close(pipefd[1]);

        // Write data to the child process
        sprintf(buffer, "Hello, child!");
        write(pipefd[0], buffer, BUFFER_SIZE);

        // Wait for the child process to complete
        wait(NULL);

        // Print the data received from the child process
        printf("Parent: Received data: %s\n", buffer);
    }
    // If there is an error
    else
    {
        perror("Error");
    }

    return 0;
}