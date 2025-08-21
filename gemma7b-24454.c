//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: recursive
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, newsockfd, portno = 8080, buffer_size = 1024, recvd_bytes, sent_bytes;
    char buffer[buffer_size];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return -1;
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept a connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        return -1;
    }

    // Send a message
    sent_bytes = send(newsockfd, "Hello, world!", buffer_size, 0);
    if (sent_bytes < 0)
    {
        perror("Error sending message");
        return -1;
    }

    // Receive a message
    recvd_bytes = recv(newsockfd, buffer, buffer_size, 0);
    if (recvd_bytes < 0)
    {
        perror("Error receiving message");
        return -1;
    }

    // Print the message
    printf("Received message: %s", buffer);

    // Close the connection
    close(newsockfd);
    close(sockfd);

    return 0;
}