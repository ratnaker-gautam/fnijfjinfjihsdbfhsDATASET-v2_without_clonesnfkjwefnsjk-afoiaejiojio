//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PINGS 10

int main()
{
    int sockfd, i, num_pings = 0, send_len, recv_len;
    char buf[1024], ping_message[] = "Ping!";
    struct sockaddr_in serv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(8));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(65432);
    serv_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send and receive pings
    for (i = 0; i < MAX_PINGS; i++)
    {
        // Send the ping message
        send_len = sendto(sockfd, ping_message, sizeof(ping_message), 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

        // Receive the response
        recv_len = recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr *)&serv_addr, NULL);

        // Print the response
        printf("Ping response: %s\n", buf);

        num_pings++;
    }

    // Close the socket
    close(sockfd);

    // Print the number of pings
    printf("Number of pings: %d\n", num_pings);

    return 0;
}