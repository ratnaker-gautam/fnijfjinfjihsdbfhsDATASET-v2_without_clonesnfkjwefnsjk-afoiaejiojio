//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/time.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in client_addr;
    char buffer[MAX_BUFFER_SIZE];
    time_t start_time, end_time;
    int packets_sent = 0, packets_received = 0;

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));

    // Bind the socket to a port
    if (bind(sockfd, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1)
    {
        // Accept a client connection
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);

        // Start the timer
        start_time = time(NULL);

        // Send and receive packets
        while (1)
        {
            // Send a packet
            sprintf(buffer, "Packet %d", packets_sent);
            send(newsockfd, buffer, MAX_BUFFER_SIZE, 0);

            // Receive a packet
            recv(newsockfd, buffer, MAX_BUFFER_SIZE, 0);

            // Increment the number of packets received
            packets_received++;

            // Check if the client has disconnected
            if (strcmp(buffer, "Disconnect") == 0)
            {
                break;
            }
        }

        // End the timer
        end_time = time(NULL);

        // Calculate the time taken for the transaction
        int time_taken = end_time - start_time;

        // Print the results
        printf("Client IP: %s\n", client_addr.sin_addr.s_addr);
        printf("Number of packets sent: %d\n", packets_sent);
        printf("Number of packets received: %d\n", packets_received);
        printf("Time taken: %d seconds\n", time_taken);
        printf("\n");

        // Close the client connection
        close(newsockfd);

        // Reset the packet counters
        packets_sent = 0;
        packets_received = 0;
    }

    return 0;
}