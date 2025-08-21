//Gemma-7B DATASET v1.0 Category: Firewall ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>

#define LISTEN_PORT 8080

int main()
{
    int sockfd, newsockfd, clientlen, flags, buflen = 1024, data_received;
    char buffer[buflen], client_ip[16];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Listen for connections
    listen(sockfd, &clientlen);

    // Accept a connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        return 1;
    }

    // Get the client IP address
    getpeername(newsockfd, client_ip, NULL);

    // Print the client IP address
    printf("Client IP: %s\n", client_ip);

    // Send a welcome message
    write(newsockfd, "Welcome to the server!", 20);

    // Receive data
    data_received = recv(newsockfd, buffer, buflen, 0);

    // Print the data
    printf("Data received: %s\n", buffer);

    // Close the connection
    close(newsockfd);

    return 0;
}