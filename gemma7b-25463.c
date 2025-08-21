//Gemma-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd, port, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_BUFFER_SIZE];
    int bytes_received, total_bytes_received = 0;
    char genome_sequence[1000000];

    // Set up the server socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error setting up the server socket");
        exit(1);
    }

    // Bind the server socket to a port
    server_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding the server socket");
        exit(1);
    }

    // Listen for clients
    while (1)
    {
        client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (client_sockfd < 0)
        {
            perror("Error accepting client connection");
            continue;
        }

        // Receive the genome sequence from the client
        bytes_received = recv(client_sockfd, buffer, MAX_BUFFER_SIZE, 0);
        if (bytes_received < 0)
        {
            perror("Error receiving genome sequence");
            continue;
        }

        // Add the genome sequence to the server's memory
        memcpy(genome_sequence, buffer, bytes_received);

        // Send a confirmation message to the client
        strcpy(buffer, "Genome sequence received.");
        send(client_sockfd, buffer, strlen(buffer), 0);

        // Close the client socket
        close(client_sockfd);

        // Increment the total number of bytes received
        total_bytes_received += bytes_received;
    }

    // Close the server socket
    close(sockfd);

    // Print the total number of bytes received
    printf("Total bytes received: %d\n", total_bytes_received);

    return 0;
}