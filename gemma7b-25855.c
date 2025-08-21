//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/time.h>

#define BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd, clientlen, n, bytes_read, i, j, k, timestamp, packets_sent, packets_received;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(5000);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    clientlen = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clientlen);
    if (newsockfd < 0) {
        perror("Error accepting client");
        exit(1);
    }

    // Send and receive packets
    packets_sent = 0;
    packets_received = 0;
    while (1) {
        // Read data from client
        bytes_read = read(newsockfd, buffer, BUFFER_SIZE);
        if (bytes_read < 0) {
            perror("Error reading data");
            exit(1);
        }

        // Write data to client
        n = write(newsockfd, buffer, bytes_read);
        if (n < 0) {
            perror("Error writing data");
            exit(1);
        }

        packets_sent++;
        packets_received++;

        // Check if client has disconnected
        if (bytes_read == 0) {
            break;
        }
    }

    // Close the socket
    close(newsockfd);
    close(sockfd);

    // Print statistics
    printf("Number of packets sent: %d\n", packets_sent);
    printf("Number of packets received: %d\n", packets_received);

    return 0;
}