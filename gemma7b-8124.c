//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: visionary
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <stdlib.h>

#define MAX_PINGS 10

int main()
{
    int sockfd, i, j, err, count = 0;
    char buf[1024];
    struct sockaddr_in serv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(6));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8888);
    serv_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send a ping packet
    for (i = 0; i < MAX_PINGS; i++)
    {
        buf[0] = 'P';
        buf[1] = 'I';
        buf[2] = 'NG';
        buf[3] = '\0';

        err = sendto(sockfd, buf, 4, 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
        if (err < 0)
        {
            perror("Error sending ping packet");
            exit(1);
        }

        // Receive a reply packet
        memset(buf, 0, 1024);
        err = recvfrom(sockfd, buf, 1024, 0, (struct sockaddr *)&serv_addr, NULL);
        if (err < 0)
        {
            perror("Error receiving reply packet");
            exit(1);
        }

        // Check if the reply is a pong
        if (buf[0] == 'P' && buf[1] == 'O' && buf[2] == 'NG')
        {
            count++;
        }
    }

    // Print the number of successful pings
    printf("Number of successful pings: %d\n", count);

    return 0;
}