//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_PINGS 5

int main()
{
    int sockfd, port, n, i;
    struct sockaddr_in serv_addr;
    char buf[1024];
    char ping_msg[] = "Ping!";

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(65535));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Define the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    serv_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send and receive ping messages
    for (i = 0; i < MAX_PINGS; i++)
    {
        // Send the ping message
        n = sendto(sockfd, ping_msg, sizeof(ping_msg), 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
        if (n < 0)
        {
            perror("Error sending ping message");
            exit(1);
        }

        // Receive the ping message
        n = recvfrom(sockfd, buf, 1024, 0, (struct sockaddr *)&serv_addr, NULL);
        if (n < 0)
        {
            perror("Error receiving ping message");
            exit(1);
        }

        // Print the ping message
        printf("Received ping: %s\n", buf);
    }

    // Close the socket
    close(sockfd);

    return 0;
}