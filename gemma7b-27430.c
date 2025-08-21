//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: high level of detail
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

#define PORT_SCAN_TARGET "192.168.1.1"
#define PORT_SCAN_RANGE_START 1
#define PORT_SCAN_RANGE_END 1024

int main()
{
    int sockfd, port, error, target_port, i;
    struct sockaddr_in sock_addr;
    char recv_buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return -1;
    }

    // Connect to the target host
    sock_addr.sin_family = AF_INET;
    sock_addr.sin_port = htons(80);
    sock_addr.sin_addr.s_addr = inet_addr(PORT_SCAN_TARGET);
    if (connect(sockfd, (struct sockaddr *)&sock_addr, sizeof(sock_addr)) < 0)
    {
        perror("Error connecting to target");
        return -1;
    }

    // Scan the specified port range
    for (port = PORT_SCAN_RANGE_START; port <= PORT_SCAN_RANGE_END; port++)
    {
        target_port = port;
        sock_addr.sin_port = htons(target_port);

        // Send a port scan request
        send(sockfd, "PORT SCAN REQUEST", 19, 0);

        // Receive the port scan response
        recv(sockfd, recv_buffer, 1024, 0);

        // Print the results
        printf("Port %d: ", target_port);
        printf("Status: %s\n", recv_buffer);
    }

    // Close the socket
    close(sockfd);

    return 0;
}