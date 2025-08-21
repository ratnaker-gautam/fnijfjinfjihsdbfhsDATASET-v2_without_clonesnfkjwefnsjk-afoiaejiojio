//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: systematic
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT_MIN 1
#define PORT_MAX 65535

int main()
{
    int sockfd, port, scan_port;
    struct sockaddr_in srv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(0));
    if (sockfd < 0)
    {
        return 1;
    }

    // Set up the server address
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_port = htons(8080);
    srv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&srv_addr, sizeof(srv_addr)) < 0)
    {
        return 1;
    }

    // Scan for ports
    for (port = PORT_MIN; port <= PORT_MAX; port++)
    {
        scan_port = htons(port);

        // Send a port scan request
        write(sockfd, &scan_port, sizeof(port));

        // Receive the port scan response
        read(sockfd, &scan_port, sizeof(port));

        // Print the results
        if (scan_port)
        {
            printf("Port %d is open.\n", scan_port);
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}