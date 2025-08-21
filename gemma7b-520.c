//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: shape shifting
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, newsockfd, portno = 8080;
    char buffer[1024];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        return 1;
    }

    // Send and receive data
    while (1)
    {
        // Receive data
        int recv_len = recv(newsockfd, buffer, 1024, 0);
        if (recv_len < 0)
        {
            perror("Error receiving data");
            break;
        }

        // Print data
        printf("Received: %s", buffer);

        // Send data
        int send_len = send(newsockfd, buffer, recv_len, 0);
        if (send_len < 0)
        {
            perror("Error sending data");
            break;
        }

        // Check if client has sent "quit"
        if (strcmp(buffer, "quit") == 0)
        {
            break;
        }
    }

    // Close connections
    close(newsockfd);
    close(sockfd);

    return 0;
}