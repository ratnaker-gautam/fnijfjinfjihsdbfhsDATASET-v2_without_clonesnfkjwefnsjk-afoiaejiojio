//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PINGS 5

int main()
{
    int sockfd, port, i, n, err;
    struct sockaddr_in serv_addr;
    char buf[1024];

    // Define the port number
    port = 8080;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Initialize the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    serv_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send ping requests
    for (i = 0; i < MAX_PINGS; i++)
    {
        // Send a ping message
        strcpy(buf, "PING");
        n = sendto(sockfd, buf, strlen(buf), 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

        // Receive the ping reply
        if (n < 0)
        {
            perror("Error sending ping");
            exit(1);
        }

        // Print the ping reply
        printf("Ping reply: %s\n", buf);
    }

    // Close the socket
    close(sockfd);

    return 0;
}