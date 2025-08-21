//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

int main()
{
    int sockfd, newsockfd, port, n;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Shock me with a port number!
    port = 6666;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to the port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1)
    {
        // Accept a client connection
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting client connection");
            continue;
        }

        // Send a shock to the client
        n = write(newsockfd, "HOLY SMOKES, YOU'RE CONNECTED!", 25);
        if (n < 0)
        {
            perror("Error sending data");
            close(newsockfd);
            continue;
        }

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}