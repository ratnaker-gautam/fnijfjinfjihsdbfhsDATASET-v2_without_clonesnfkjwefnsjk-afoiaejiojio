//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define BUFFER_SIZE 128

int main()
{
    int sockfd, port, n, i, j, k;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr;

    // Open a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(6));
    if (sockfd < 0)
    {
        perror("Error opening socket");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send a ping message
    n = sendto(sockfd, "PING", 5, 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (n < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive the pong message
    n = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&server_addr, NULL);
    if (n < 0)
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