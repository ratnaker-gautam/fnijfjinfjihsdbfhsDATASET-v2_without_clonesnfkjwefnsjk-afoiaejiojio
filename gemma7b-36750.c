//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>

int main()
{
    int sockfd, newsockfd, portno = 8080;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind socket to port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept connection
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Send and receive data
    printf("Client connected: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
    while (1)
    {
        // Receive data
        int bytes_received = recv(newsockfd, buffer, 1024, 0);
        if (bytes_received < 0)
        {
            perror("Error receiving data");
            break;
        }

        // Print data
        printf("Received: %s\n", buffer);

        // Send data
        int bytes_sent = send(newsockfd, buffer, bytes_received, 0);
        if (bytes_sent < 0)
        {
            perror("Error sending data");
            break;
        }

        // Check if client has disconnected
        if (bytes_received == 0)
        {
            break;
        }
    }

    // Close connections
    close(newsockfd);
    close(sockfd);

    return 0;
}