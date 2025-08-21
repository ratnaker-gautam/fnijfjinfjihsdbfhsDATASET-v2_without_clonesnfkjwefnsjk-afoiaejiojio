//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <time.h>

#define SERVER_PORT 8888
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    time_t start_time, end_time, total_time;
    int packets_sent = 0, packets_received = 0;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind to port
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Wait for client connection
    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Start timer
    start_time = time(NULL);

    // Send and receive packets
    while (1)
    {
        // Send packet
        memset(buffer, 0, BUFFER_SIZE);
        sprintf(buffer, "Packet %d", packets_sent);
        send(newsockfd, buffer, BUFFER_SIZE, 0);
        packets_sent++;

        // Receive packet
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(newsockfd, buffer, BUFFER_SIZE, 0);
        if (bytes_received > 0)
        {
            packets_received++;
            printf("Received packet: %s\n", buffer);
        }
    }

    // End timer
    end_time = time(NULL);
    total_time = end_time - start_time;

    // Calculate statistics
    int packets_lost = packets_sent - packets_received;
    double loss_rate = (double)packets_lost / (double)packets_sent * 100;

    // Print statistics
    printf("Total time: %.2f seconds\n", total_time);
    printf("Packets sent: %d\n", packets_sent);
    printf("Packets received: %d\n", packets_received);
    printf("Packets lost: %d (%.2f%%)\n", packets_lost, loss_rate);

    // Close connections
    close(newsockfd);
    close(sockfd);

    return 0;
}