//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>

#define MAX_PACKET_SIZE 1024

int main()
{
    int sockfd, sin_port, i, j, k, n, recv_len, sent_len;
    struct sockaddr_in serv_addr;
    char send_packet[MAX_PACKET_SIZE], recv_packet[MAX_PACKET_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(8));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Define the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(65432);
    serv_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send packets
    for (i = 0; i < 10; i++)
    {
        // Generate a random packet
        for (j = 0; j < MAX_PACKET_SIZE; j++)
        {
            send_packet[j] = rand() % 256;
        }

        // Send the packet
        sent_len = sendto(sockfd, send_packet, MAX_PACKET_SIZE, 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
        if (sent_len < 0)
        {
            perror("Error sending packet");
            exit(1);
        }

        // Receive the packet
        recv_len = recvfrom(sockfd, recv_packet, MAX_PACKET_SIZE, 0, (struct sockaddr *)&serv_addr, NULL);
        if (recv_len < 0)
        {
            perror("Error receiving packet");
            exit(1);
        }

        // Compare the packets
        for (k = 0; k < MAX_PACKET_SIZE; k++)
        {
            if (send_packet[k] != recv_packet[k])
            {
                printf("Error: packets do not match.\n");
                exit(1);
            }
        }

        // Print a message
        printf("Packet %d sent and received successfully.\n", i + 1);
    }

    // Close the socket
    close(sockfd);

    return 0;
}