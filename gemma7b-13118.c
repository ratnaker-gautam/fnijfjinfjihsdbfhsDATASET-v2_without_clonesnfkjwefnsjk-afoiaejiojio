//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: medieval
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_PINGS 5

int main()
{
    int sockfd, i, send_len, recv_len;
    struct sockaddr_in servaddr;
    char buf[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(8));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Set up the server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(1234);
    servaddr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send and receive pings
    for (i = 0; i < MAX_PINGS; i++)
    {
        // Send a ping
        send_len = sendto(sockfd, "PING", 5, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
        if (send_len < 0)
        {
            perror("Error sending ping");
            return 1;
        }

        // Receive a pong
        recv_len = recvfrom(sockfd, buf, 1024, 0, (struct sockaddr *)&servaddr, NULL);
        if (recv_len < 0)
        {
            perror("Error receiving pong");
            return 1;
        }

        // Print the pong
        printf("Pong: %s\n", buf);
    }

    // Close the socket
    close(sockfd);

    return 0;
}