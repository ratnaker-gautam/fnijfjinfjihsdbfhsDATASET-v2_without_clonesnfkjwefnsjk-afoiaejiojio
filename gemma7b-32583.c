//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: Dennis Ritchie
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_NAME "localhost"
#define SERVER_PORT 8080

int main()
{
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[1024];
    int bytes_received;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Connect to the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_NAME);
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error connecting to server");
        return 1;
    }

    // Send a ping message
    printf("Sending ping message...\n");
    write(sockfd, "PING", 5);

    // Receive the ping response
    bytes_received = read(sockfd, buffer, 1024);
    if (bytes_received > 0)
    {
        // Print the ping response
        printf("Received ping response: %s\n", buffer);
    }

    // Close the socket
    close(sockfd);

    return 0;
}