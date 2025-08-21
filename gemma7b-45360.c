//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <string.h>

#define MAX_PINGS 20
#define BUFFER_SIZE 128

int main()
{
    int sockfd, port, i, flags, ret, len;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(5));
    if (sockfd < 0)
    {
        perror("Socket error");
        exit(1);
    }

    // Server address setup
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send and receive ping messages
    for (i = 0; i < MAX_PINGS; i++)
    {
        // Prepare ping message
        sprintf(buffer, "Ping %d!", i);

        // Send ping message
        ret = sendto(sockfd, buffer, BUFFER_SIZE, flags, (struct sockaddr *)&server_addr, len);
        if (ret < 0)
        {
            perror("Send error");
            exit(1);
        }

        // Receive ping response
        ret = recvfrom(sockfd, buffer, BUFFER_SIZE, flags, (struct sockaddr *)&server_addr, &len);
        if (ret < 0)
        {
            perror("Receive error");
            exit(1);
        }

        // Print ping response
        printf("Received response: %s\n", buffer);
    }

    // Close socket
    close(sockfd);

    return 0;
}