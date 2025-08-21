//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>

int main()
{
    int sockfd, sin_port, n, bytes_sent, bytes_recv, flags, retval;
    struct sockaddr_in srv_addr;
    char buffer[1024];

    // Open a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd < 0)
    {
        perror("Error opening socket");
        exit(1);
    }

    // Set up the server address
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_port = htons(8080);
    srv_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&srv_addr, sizeof(srv_addr)) < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a ping message
    sprintf(buffer, "Ping!");
    bytes_sent = send(sockfd, buffer, strlen(buffer) + 1, flags);
    if (bytes_sent < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive the pong message
    bytes_recv = recv(sockfd, buffer, sizeof(buffer), flags);
    if (bytes_recv < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the pong message
    printf("Pong: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}