//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define SERVER_PORT 8888
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, port, clientlen, recvlen;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr, client_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    serv_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, &clientlen);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Receive data from the client
    recvlen = recv(newsockfd, buffer, BUFFER_SIZE, 0);
    if (recvlen < 0)
    {
        perror("Error receiving data");
        exit(1);
    }

    // Print the data received from the client
    printf("Data received from client: %s\n", buffer);

    // Send data to the client
    send(newsockfd, buffer, recvlen, 0);

    // Close the client connection
    close(newsockfd);

    return 0;
}