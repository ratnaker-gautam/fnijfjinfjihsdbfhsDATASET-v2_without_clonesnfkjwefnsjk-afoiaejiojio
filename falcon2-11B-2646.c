//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CONNECTION_LEN 1024

int main(int argc, char *argv[])
{
    // Check for correct usage
    if (argc!= 2)
    {
        fprintf(stderr, "Usage: %s <server ip address>\n", argv[0]);
        return 1;
    }

    // Create a socket
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("socket creation failed");
        return 1;
    }

    // Create a server structure
    struct sockaddr_in server;
    bzero((char *) &server, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(5000); // example port
    if (inet_pton(AF_INET, argv[1], &server.sin_addr) <= 0)
    {
        fprintf(stderr, "Invalid address '%s'\n", argv[1]);
        return 1;
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *) &server, sizeof(server)) == -1)
    {
        perror("connection failed");
        return 1;
    }

    // Send message to server
    char message[MAX_CONNECTION_LEN] = "Hello, Server!";
    if (send(sockfd, message, strlen(message), 0) < 0)
    {
        perror("send failed");
        return 1;
    }

    // Receive message from server
    char buffer[MAX_CONNECTION_LEN];
    if (recv(sockfd, buffer, MAX_CONNECTION_LEN, 0) < 0)
    {
        perror("recv failed");
        return 1;
    }

    // Print received message
    printf("Received message: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}