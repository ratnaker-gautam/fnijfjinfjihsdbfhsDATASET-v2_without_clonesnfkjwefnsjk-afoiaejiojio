//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: high level of detail
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PACKET_SIZE 1024

int main()
{
    int sockfd, port, n, send_len, recv_len;
    struct sockaddr_in servaddr;
    char packet[MAX_PACKET_SIZE];

    // Define the port number
    port = 8080;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Prepare the server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    servaddr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send a packet
    send_len = sendto(sockfd, packet, MAX_PACKET_SIZE, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (send_len < 0)
    {
        perror("Error sending packet");
        return 1;
    }

    // Receive a packet
    recv_len = recvfrom(sockfd, packet, MAX_PACKET_SIZE, 0, (struct sockaddr *)&servaddr, NULL);
    if (recv_len < 0)
    {
        perror("Error receiving packet");
        return 1;
    }

    // Print the received packet
    printf("Received packet: %s\n", packet);

    // Close the socket
    close(sockfd);

    return 0;
}