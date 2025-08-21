//Gemma-7B DATASET v1.0 Category: Internet Speed Test Application ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>

#define PORT 8888

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    clock_t start, end;
    double time_taken;
    int i, data_sent = 0, data_received = 0;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Wait for a client to connect
    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting client");
        exit(1);
    }

    // Start the timer
    start = clock();

    // Send and receive data
    for (i = 0; i < 1024; i++)
    {
        buffer[i] = 'a';
        send(newsockfd, buffer, 1024, 0);
        recv(newsockfd, buffer, 1024, 0);
        data_sent++;
        data_received++;
    }

    // Stop the timer
    end = clock();

    // Calculate the time taken
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    // Close the socket
    close(newsockfd);

    // Print the results
    printf("Time taken: %.2f seconds\n", time_taken);
    printf("Data sent: %d bytes\n", data_sent);
    printf("Data received: %d bytes\n", data_received);

    return 0;
}