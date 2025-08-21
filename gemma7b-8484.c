//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_NAME "192.168.1.1"
#define PORT 8080

int main()
{
    int sockfd, err, bytes_sent, bytes_received;
    struct sockaddr_in server_addr;
    char message[1024] = "Hello, world!";

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_NAME);

    // Connect to the server
    err = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (err < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a message to the server
    bytes_sent = send(sockfd, message, sizeof(message), 0);
    if (bytes_sent < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive a message from the server
    bytes_received = recv(sockfd, message, sizeof(message), 0);
    if (bytes_received < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the received message
    printf("Received message: %s\n", message);

    // Close the socket
    close(sockfd);

    return 0;
}