//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: curious
#include <stdio.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PINGS 10

int main()
{
    int sockfd, newsockfd, port = 6969, i, j;
    char buffer[1024], hostname[256], ping_response[1024];
    struct sockaddr_in server_addr, client_addr;
    struct ping_message
    {
        char message[1024];
        int sequence_number;
    } ping_messages[MAX_PINGS];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting client");
            continue;
        }

        // Receive the client's message
        recv(newsockfd, buffer, 1024, 0);
        printf("Client: %s\n", buffer);

        // Send a ping response
        ping_messages[i].sequence_number = i;
        strcpy(ping_messages[i].message, "Ping! From server!");
        send(newsockfd, ping_messages[i].message, 1024, 0);
        i++;

        // Close the connection
        close(newsockfd);
    }

    return 0;
}