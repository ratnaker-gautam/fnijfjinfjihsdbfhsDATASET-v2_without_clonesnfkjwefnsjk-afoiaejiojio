//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define SERVER_PORT 8080
#define SERVER_IP "192.168.1.10"

int main()
{
    int sockfd, port, n, client_len;
    struct sockaddr_in server_addr, client_addr;
    char buf[1024];

    time_t t = time(NULL);
    struct tm *tm = localtime(&t);

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_family = AF_INET;
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    client_len = sizeof(client_addr);
    while (1)
    {
        // Accept a connection
        sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (sockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        // Send a message to the client
        n = write(sockfd, "Hello, client!", 13);
        if (n < 0)
        {
            perror("Error sending message");
            close(sockfd);
            continue;
        }

        // Close the connection
        close(sockfd);
    }

    return 0;
}