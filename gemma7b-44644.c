//Gemma-7B DATASET v1.0 Category: Interprocess communication ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/wait.h>

int main()
{
    int sockfd, newsockfd, pid, yes = 1;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));

    // Listen for connections
    listen(sockfd, 5);

    // Accept a connection
    newsockfd = accept(sockfd, NULL, NULL);

    // Fork a child process
    pid = fork();

    // If the child process is created, the parent continues to listen for connections
    if (pid == 0)
    {
        // Close the parent socket
        close(sockfd);

        // Send a message to the child
        write(newsockfd, "Hello, child!", 13);

        // Receive a message from the child
        read(newsockfd, buffer, 1024);

        // Print the message from the child
        printf("Received: %s\n", buffer);

        // Close the child socket
        close(newsockfd);

        // Exit the child process
        exit(0);
    }

    // The parent process continues to listen for connections

    // Close the child socket
    close(newsockfd);

    // Wait for the child process to complete
    wait(NULL);

    return 0;
}