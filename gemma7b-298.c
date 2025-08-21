//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define MONITOR_INTERVAL 60

int main()
{
    int sockfd, clientfd, nread, port, status = 0;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));

    // Connect to the server
    clientfd = connect(sockfd, NULL, NULL);

    // Monitor the server uptime
    while (1)
    {
        // Send a ping message
        write(clientfd, "PING", 5);

        // Receive the server's response
        nread = read(clientfd, buffer, 1024);

        // Check if the server is alive
        if (nread < 0)
        {
            status = 1;
            break;
        }

        // Print the server's response
        printf("Server response: %s\n", buffer);

        // Sleep for the monitoring interval
        sleep(MONITOR_INTERVAL);
    }

    // Close the socket
    close(sockfd);

    // Check if the server is down
    if (status)
    {
        printf("Error: Server is down.\n");
    }
    else
    {
        printf("Server is up and running.\n");
    }

    return 0;
}