//Gemma-7B DATASET v1.0 Category: Internet Speed Test Application ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netdb.h>
#include <time.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    double start_time, end_time, total_time;
    long int total_bytes = 0;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Wait for a client to connect
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Start the timer
    start_time = time(NULL);

    // Receive data from the client
    while (total_bytes < 1000000)
    {
        int bytes_received = recv(newsockfd, buffer, 1024, 0);
        total_bytes += bytes_received;
    }

    // Stop the timer
    end_time = time(NULL);

    // Calculate the total time taken
    total_time = end_time - start_time;

    // Send the results to the client
    printf("Total time taken: %f seconds\n", total_time);
    printf("Total bytes received: %ld\n", total_bytes);
    send(newsockfd, buffer, 1024, 0);

    // Close the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}