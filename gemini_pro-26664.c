//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT_RANGE_START 1
#define PORT_RANGE_END 65535
#define MAX_PORTS 100

int main()
{
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("socket");
        exit(1);
    }

    // Set the server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Scan ports
    for (int port = PORT_RANGE_START; port <= PORT_RANGE_END; port++)
    {
        // Set the port number
        servaddr.sin_port = htons(port);

        // Connect to the server
        if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == 0)
        {
            printf("Port %d is open\n", port);
        }
        else
        {
            printf("Port %d is closed\n", port);
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}