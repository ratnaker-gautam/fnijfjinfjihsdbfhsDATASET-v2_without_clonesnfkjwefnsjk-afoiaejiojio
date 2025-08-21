//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define SERVER_PORT 8080
#define SERVER_NAME "localhost"

int main()
{
    int sockfd, clientfd, n, i, j, k;
    struct sockaddr_in server_addr, client_addr;
    char buf[1024];
    time_t start_time, end_time, uptime;
    int uptime_seconds = 0;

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

    // Listen for clients
    while (1)
    {
        // Accept a client connection
        clientfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (clientfd < 0)
        {
            perror("Error accepting client connection");
            continue;
        }

        // Start the timer
        start_time = time(NULL);

        // Send and receive data
        n = read(clientfd, buf, 1024);
        if (n < 0)
        {
            perror("Error reading data");
            close(clientfd);
            continue;
        }
        write(clientfd, buf, n);

        // End the timer
        end_time = time(NULL);

        // Calculate the uptime
        uptime = end_time - start_time;
        uptime_seconds = uptime * 60 + fmod(uptime, 60);

        // Send the uptime
        buf[0] = 'U';
        buf[1] = 'P';
        buf[2] = ':';
        buf[3] = (uptime_seconds / 60) + '0';
        buf[4] = ':';
        buf[5] = (uptime_seconds % 60) + '0';
        buf[6] = '\n';
        write(clientfd, buf, 7);

        // Close the client connection
        close(clientfd);
    }

    return 0;
}