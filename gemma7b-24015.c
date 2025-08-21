//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: enthusiastic
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, newsockfd, port, i, n, recvlen;
    char buffer[1024];
    struct sockaddr_in server_addr, client_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Bind the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8888);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    // Listen for clients
    listen(sockfd, 5);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        return 1;
    }

    // Receive data from the client
    recvlen = recv(newsockfd, buffer, 1024, 0);
    if (recvlen < 0)
    {
        perror("Error receiving data");
        return 1;
    }

    // Print the data received from the client
    printf("Data received from client: %s\n", buffer);

    // Send data back to the client
    n = send(newsockfd, buffer, recvlen, 0);
    if (n < 0)
    {
        perror("Error sending data");
        return 1;
    }

    // Close the client connection
    close(newsockfd);

    return 0;
}