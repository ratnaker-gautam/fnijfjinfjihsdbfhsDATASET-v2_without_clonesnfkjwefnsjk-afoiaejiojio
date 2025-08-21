//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define SERVER_NAME "localhost"
#define SERVER_PORT 5000

int main()
{
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[1024];
    int bytes_sent = 0, bytes_received = 0;
    char message[1024] = "Hello, world!";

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
    server_addr.sin_addr.s_addr = inet_addr(SERVER_NAME);

    // Send a message to the server
    bytes_sent = sendto(sockfd, message, sizeof(message), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (bytes_sent < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive a message from the server
    bytes_received = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&server_addr, NULL);
    if (bytes_received < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the received message
    printf("Received: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}