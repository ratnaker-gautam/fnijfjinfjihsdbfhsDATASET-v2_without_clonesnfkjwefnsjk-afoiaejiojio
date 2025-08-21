//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CONNECTIONS 10

int main()
{
    int sockfd, newsockfd, portno, numbytes, client_addr_len;
    char buffer[1024];
    struct sockaddr_in server_addr, client_addr;

    // Bind a socket to a port
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, MAX_CONNECTIONS);

    // Accept a connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Send a message to the client
    sprintf(buffer, "Hello, %s!", client_addr.sin_addr.s_addr);
    numbytes = send(newsockfd, buffer, strlen(buffer), 0);
    if (numbytes < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive a message from the client
    numbytes = recv(newsockfd, buffer, sizeof(buffer), 0);
    if (numbytes < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the client's message
    printf("Client: %s\n", buffer);

    // Close the connection
    close(newsockfd);

    return 0;
}