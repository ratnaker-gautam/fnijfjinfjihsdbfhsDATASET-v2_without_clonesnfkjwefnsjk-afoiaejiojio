//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

// This program will scan ports 1-65535 on the specified IP address.
// It will print out the port numbers that are open.

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s <IP address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Get the IP address from the command line arguments.
    char *ip_address = argv[1];

    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket options.
    int reuse_addr = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &reuse_addr, sizeof(reuse_addr)) == -1)
    {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    // Bind the socket to the IP address.
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip_address);
    addr.sin_port = htons(0);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1)
    {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections on the socket.
    if (listen(sockfd, 5) == -1)
    {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Scan ports 1-65535.
    for (int port = 1; port <= 65535; port++)
    {
        // Create a new socket for each port.
        int new_sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (new_sockfd == -1)
        {
            perror("socket");
            return EXIT_FAILURE;
        }

        // Set the socket options.
        reuse_addr = 1;
        if (setsockopt(new_sockfd, SOL_SOCKET, SO_REUSEADDR, &reuse_addr, sizeof(reuse_addr)) == -1)
        {
            perror("setsockopt");
            return EXIT_FAILURE;
        }

        // Connect to the remote host on the specified port.
        addr.sin_port = htons(port);
        if (connect(new_sockfd, (struct sockaddr *)&addr, sizeof(addr)) == 0)
        {
            // The port is open.
            printf("Port %d is open.\n", port);
        }
        else
        {
            // The port is closed.
            //printf("Port %d is closed.\n", port);
        }

        // Close the new socket.
        close(new_sockfd);
    }

    // Close the socket.
    close(sockfd);

    return EXIT_SUCCESS;
}