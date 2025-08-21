//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: genius
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_PACKET_SIZE 1024

int main()
{
    int sockfd, port, i, recv_len, send_len;
    char buffer[MAX_PACKET_SIZE];
    struct sockaddr_in server_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(5));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Define the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send a ping packet
    send_len = sendto(sockfd, buffer, MAX_PACKET_SIZE, 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (send_len < 0)
    {
        perror("Error sending packet");
        exit(1);
    }

    // Receive a ping response
    recv_len = recvfrom(sockfd, buffer, MAX_PACKET_SIZE, 0, (struct sockaddr *)&server_addr, NULL);
    if (recv_len < 0)
    {
        perror("Error receiving packet");
        exit(1);
    }

    // Print the ping response
    printf("Ping response: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}