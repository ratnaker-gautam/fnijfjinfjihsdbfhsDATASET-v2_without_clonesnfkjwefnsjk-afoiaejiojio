//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: shocked
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_PINGS 5

int main()
{
    int sockfd;
    struct sockaddr_in servaddr;
    char buf[1024];
    int i, j, ping_count = 0, success_count = 0;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(23));
    if (sockfd == -1)
    {
        perror("Socket creation error");
        exit(1);
    }

    // Define the server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(65432);
    servaddr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Ping the server
    for (i = 0; i < MAX_PINGS; i++)
    {
        // Send a ping message
        sprintf(buf, "Ping!");
        sendto(sockfd, buf, strlen(buf) + 1, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));

        // Receive the reply
        recvfrom(sockfd, buf, 1024, 0, (struct sockaddr *)&servaddr, NULL);

        // Check if the reply is successful
        if (strcmp(buf, "Pong!") == 0)
        {
            success_count++;
        }

        // Increment the ping count
        ping_count++;
    }

    // Print the results
    printf("Total pings: %d\n", ping_count);
    printf("Number of successful pings: %d\n", success_count);
    printf("Percentage of success: %.2f%%", (float)success_count / (float)ping_count * 100);

    // Close the socket
    close(sockfd);

    return 0;
}