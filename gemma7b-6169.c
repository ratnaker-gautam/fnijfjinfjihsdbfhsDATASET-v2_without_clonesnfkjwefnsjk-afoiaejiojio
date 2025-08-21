//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>

int main()
{
    int sockfd, port, n;
    char buf[1024];
    struct sockaddr_in servaddr;

    // Bind a port
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept a connection
    servaddr.sin_port = htons(0);
    n = accept(sockfd, (struct sockaddr *)&servaddr, NULL);
    if (n < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Receive data
    n = recv(n, buf, 1024, 0);
    if (n < 0)
    {
        perror("Error receiving data");
        exit(1);
    }

    // Print data
    printf("Received data: %s", buf);

    // Send data
    n = send(n, buf, n, 0);
    if (n < 0)
    {
        perror("Error sending data");
        exit(1);
    }

    // Close the connection
    close(n);
    close(sockfd);

    return 0;
}