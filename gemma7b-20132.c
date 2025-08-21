//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PINGS 10
#define PORT 5000

int main()
{
    int sockfd, newsockfd, port, client_len, i, status, ping_num = 0;
    char buffer[1024], hostname[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, &client_len);

    // Loop to receive pings
    while (ping_num < MAX_PINGS)
    {
        newsockfd = accept(sockfd, NULL, NULL);

        // Get the hostname of the client
        gethostname(hostname, sizeof(hostname));

        // Send a welcome message
        write(newsockfd, "Welcome to the ping test!", 29);

        // Receive the ping message
        read(newsockfd, buffer, 1024);

        // Print the ping message
        printf("Received ping from %s: %s\n", hostname, buffer);

        // Increment the ping number
        ping_num++;

        // Close the connection
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}