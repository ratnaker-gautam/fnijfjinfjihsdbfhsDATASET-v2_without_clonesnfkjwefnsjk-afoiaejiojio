//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define SERVER_PORT 8888

int main()
{
    int sockfd, port, n, server_sockfd;
    struct sockaddr_in server_addr;
    char buf[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Connect to the server
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a ping message
    sprintf(buf, "Ping!");
    n = send(sockfd, buf, sizeof(buf), 0);
    if (n < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive the server's response
    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the server's response
    printf("Server's response: %s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}