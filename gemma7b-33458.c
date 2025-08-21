//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: invasive
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

int main()
{
    int sockfd, port, n, i, target_port;
    char buf[1024];
    struct sockaddr_in server_addr;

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

    // Listen for connections
    n = listen(sockfd, 1);
    if (n < 0)
    {
        perror("Error listening");
        return 1;
    }

    // Accept a connection
    struct sockaddr_in client_addr;
    int client_len = sizeof(client_addr);
    int connfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (connfd < 0)
    {
        perror("Error accepting connection");
        return 1;
    }

    // Send a message to the client
    target_port = rand() % 1000;
    sprintf(buf, "Hello, world! The target port is %d", target_port);
    send(connfd, buf, strlen(buf), 0);

    // Receive a message from the client
    recv(connfd, buf, 1024, 0);
    printf("Received message: %s", buf);

    // Close the connection
    close(connfd);

    return 0;
}