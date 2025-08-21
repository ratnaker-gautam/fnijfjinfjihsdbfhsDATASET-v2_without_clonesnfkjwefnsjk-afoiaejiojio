//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

#define MAX_PINGS 5
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, port, i, j, num_pings, bytes_sent, bytes_recv;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd == -1)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Connect to the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send and receive pings
    num_pings = 0;
    while (num_pings < MAX_PINGS)
    {
        // Send a ping message
        printf("Sending ping...\n");
        sprintf(buffer, "Ping!");
        bytes_sent = send(sockfd, buffer, BUFFER_SIZE, 0);
        if (bytes_sent == -1)
        {
            perror("Error sending ping");
            exit(1);
        }

        // Receive the ping response
        bytes_recv = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (bytes_recv == -1)
        {
            perror("Error receiving ping response");
            exit(1);
        }

        // Print the ping response
        printf("Received ping: %s\n", buffer);

        // Increment the number of pings
        num_pings++;
    }

    // Close the socket
    close(sockfd);

    return 0;
}