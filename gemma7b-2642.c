//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define MAX_PACKET_SIZE 1024
#define LISTEN_PORT 5000
#define BROADCAST_ADDRESS "255.255.255.255"

int main() {
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_PACKET_SIZE];
    time_t start_time, end_time;
    int packets_sent = 0, packets_received = 0;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(50));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = LISTEN_PORT;
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1) {
        // Get the client's address and port number
        clientlen = sizeof(client_addr);
        newsockfd = recvfrom(sockfd, buffer, MAX_PACKET_SIZE, 0, (struct sockaddr *)&client_addr, &clientlen);

        // Check if the client is broadcasting
        if (client_addr.sin_addr.s_addr == inet_addr(BROADCAST_ADDRESS)) {
            packets_received++;
        } else {
            packets_sent++;
        }

        // Send a response to the client
        sendto(newsockfd, buffer, MAX_PACKET_SIZE, 0, (struct sockaddr *)&client_addr, clientlen);
    }

    // Calculate the time taken to send and receive packets
    start_time = time(NULL);
    end_time = time(NULL);
    printf("Time taken to send and receive packets: %d seconds\n", end_time - start_time);

    // Print the number of packets sent and received
    printf("Number of packets sent: %d\n", packets_sent);
    printf("Number of packets received: %d\n", packets_received);

    // Close the socket
    close(sockfd);

    return 0;
}