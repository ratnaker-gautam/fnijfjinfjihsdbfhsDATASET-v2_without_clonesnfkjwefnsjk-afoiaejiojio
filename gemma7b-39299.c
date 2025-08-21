//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: energetic
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PINGS 10
#define PING_INTERVAL 2

int main()
{
    int sockfd, newsockfd, port = 8888;
    struct sockaddr_in serv_addr;
    char buffer[1024];
    time_t start, end;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    serv_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Start the timer
    start = time(NULL);

    // Send and receive pings
    for (int i = 0; i < MAX_PINGS; i++)
    {
        // Send a ping
        sprintf(buffer, "Ping!");
        write(newsockfd, buffer, strlen(buffer) + 1);

        // Receive a pong
        read(newsockfd, buffer, 1024);
        printf("Pong: %s\n", buffer);

        // Sleep for the ping interval
        sleep(PING_INTERVAL);
    }

    // Stop the timer
    end = time(NULL);

    // Calculate the total time
    int total_time = end - start;

    // Print the total time
    printf("Total time: %d seconds\n", total_time);

    // Close the socket
    close(sockfd);

    return 0;
}