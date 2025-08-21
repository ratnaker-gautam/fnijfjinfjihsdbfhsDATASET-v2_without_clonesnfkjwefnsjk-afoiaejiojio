//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_PINGS 5
#define SERVER_PORT 8080

int main()
{
    int sockfd, port, i, status, server_fd;
    char buffer[1024];
    struct sockaddr_in server_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Connect to the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    status = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (status < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send and receive pings
    for (i = 0; i < MAX_PINGS; i++)
    {
        printf("Sending ping...\n");
        send(sockfd, "PING", 5, 0);

        printf("Waiting for response...\n");
        recv(sockfd, buffer, 1024, 0);

        printf("Received response: %s\n", buffer);
    }

    // Close the socket
    close(sockfd);

    return 0;
}