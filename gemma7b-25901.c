//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: expert-level
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PORT 65535

int main()
{
    int sockfd, port, n, err, i;
    char buf[1024];
    struct sockaddr_in srv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(0));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&srv_addr, sizeof(srv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept a connection
    n = accept(sockfd, NULL, NULL);
    if (n < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Send a message to the client
    sprintf(buf, "Hello, world!");
    send(n, buf, strlen(buf) + 1, 0);

    // Receive a message from the client
    recv(n, buf, 1024, 0);

    // Print the client's message
    printf("Client: %s\n", buf);

    // Close the connection
    close(n);

    // Close the socket
    close(sockfd);

    return 0;
}