//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: energetic
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_IP "192.168.1.1"
#define SERVER_PORT 8080

int main()
{
    int sockfd, n, bytes_sent, bytes_received;
    struct sockaddr_in servaddr;
    char buffer[1024] = "Hey, Server!";

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Connect to the server
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SERVER_PORT);
    servaddr.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error connecting to server");
        return 1;
    }

    // Send a message to the server
    bytes_sent = send(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_sent < 0)
    {
        perror("Error sending message");
        return 1;
    }

    // Receive a message from the server
    bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_received < 0)
    {
        perror("Error receiving message");
        return 1;
    }

    // Print the server's response
    printf("Server's response: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}