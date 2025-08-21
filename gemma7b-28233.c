//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, port, n, clientfd;
    struct sockaddr_in server_addr, client_addr;
    char buf[1024];

    // Secret port number
    port = 8888;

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
    n = listen(sockfd, 1);
    if (n < 0)
    {
        perror("Error listening for clients");
        exit(1);
    }

    // Accept a client connection
    clientfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (clientfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send a message to the client
    sprintf(buf, "Hello, client!");
    send(clientfd, buf, strlen(buf), 0);

    // Receive a message from the client
    recv(clientfd, buf, 1024, 0);
    printf("Client: %s\n", buf);

    // Close the client connection
    close(clientfd);

    // Close the socket
    close(sockfd);

    return 0;
}