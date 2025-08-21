//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>
#include <string.h>

#define MAX_PINGS 10
#define BUFFER_SIZE 128

int main()
{
    int sockfd, port, i, j, ping_cnt = 0, status, flags = 1;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr;

    // Open a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Connect to the server
    status = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Send a ping message
    send(sockfd, "PING", 5, flags);

    // Listen for a ping reply
    j = recv(sockfd, buffer, BUFFER_SIZE, flags);

    // Check if the ping reply is successful
    if (j > 0)
    {
        printf("Ping successful!\n");
        ping_cnt++;
    }

    // Repeat the process for the remaining pings
    for (i = 0; i < MAX_PINGS - 1; i++)
    {
        send(sockfd, "PING", 5, flags);
        j = recv(sockfd, buffer, BUFFER_SIZE, flags);

        if (j > 0)
        {
            printf("Ping successful!\n");
            ping_cnt++;
        }
    }

    // Close the socket
    close(sockfd);

    // Print the number of successful pings
    printf("Total number of successful pings: %d\n", ping_cnt);

    return 0;
}