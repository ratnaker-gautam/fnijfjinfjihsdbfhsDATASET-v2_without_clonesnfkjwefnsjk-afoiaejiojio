//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, pid;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Bind socket to port
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Create a new process for each client
    pid = fork();

    // If the process is the child, handle the client
    if (pid == 0)
    {
        // Close the listening socket
        close(sockfd);

        // Send a welcome message
        write(newsockfd, "Welcome to the C Simple Web Server!", 40);

        // Receive the client's message
        read(newsockfd, buffer, 1024);

        // Print the client's message
        printf("Client: %s\n", buffer);

        // Send a response
        write(newsockfd, "Hello, world!", 13);

        // Close the client socket
        close(newsockfd);

        // Exit the child process
        exit(0);
    }

    // Close the client socket
    close(newsockfd);

    return 0;
}