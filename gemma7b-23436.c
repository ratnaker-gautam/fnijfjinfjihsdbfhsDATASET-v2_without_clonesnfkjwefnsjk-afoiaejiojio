//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, n, port = SERVER_PORT, err;
    struct sockaddr_in server_addr;
    char buf[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Connect to the server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a ping message
    sprintf(buf, "PING");
    n = send(sockfd, buf, strlen(buf) + 1, 0);
    if (n < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive a response
    n = recv(sockfd, buf, 1024, 0);
    if (n < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the response
    printf("Received: %s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}