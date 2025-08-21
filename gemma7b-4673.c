//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    // Create a list of hosts to ping
    char *hosts[] = {"192.168.1.1", "192.168.1.2", "192.168.1.3"};

    // Define the ping function
    int ping(char *host)
    {
        int sockfd, bytes_sent, bytes_recv, status;
        struct sockaddr_in serv_addr;
        char buffer[MAX_BUFFER_SIZE];

        // Create a socket
        sockfd = socket(AF_INET, SOCK_DGRAM, htons(8));

        // Set up the server address
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(8);
        inet_pton(AF_INET, host, &serv_addr.sin_addr);

        // Send a ping message
        bytes_sent = sendto(sockfd, "PING", 5, 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

        // Receive the reply message
        bytes_recv = recvfrom(sockfd, buffer, MAX_BUFFER_SIZE, 0, (struct sockaddr *)&serv_addr, NULL);

        // Check if the ping was successful
        if (strcmp(buffer, "PONG") == 0)
        {
            status = 0;
        }
        else
        {
            status = 1;
        }

        // Close the socket
        close(sockfd);

        return status;
    }

    // Ping each host
    for (int i = 0; i < 3; i++)
    {
        if (ping(hosts[i]) == 0)
        {
            printf("%s is online.\n", hosts[i]);
        }
        else
        {
            printf("%s is offline.\n", hosts[i]);
        }
    }

    return 0;
}