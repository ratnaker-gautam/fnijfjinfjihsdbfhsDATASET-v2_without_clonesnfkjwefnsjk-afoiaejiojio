//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PORTS 65535

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket options.
    int optval = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
        perror("setsockopt");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Set the socket address.
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(0);  // Let the OS choose the port.
    if (inet_pton(AF_INET, argv[1], &addr.sin_addr) != 1) {
        perror("inet_pton");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Bind the socket to the address.
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Get the port number that the OS chose.
    socklen_t addrlen = sizeof(addr);
    if (getsockname(sockfd, (struct sockaddr *)&addr, &addrlen) == -1) {
        perror("getsockname");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Print the port number.
    printf("Listening on port %d\n", ntohs(addr.sin_port));

    // Scan the ports.
    for (unsigned int port = 1; port <= MAX_PORTS; port++) {
        // Create a socket.
        int sockfd2 = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd2 == -1) {
            perror("socket");
            close(sockfd);
            return EXIT_FAILURE;
        }

        // Set the socket address.
        struct sockaddr_in addr2;
        memset(&addr2, 0, sizeof(addr2));
        addr2.sin_family = AF_INET;
        addr2.sin_port = htons(port);
        if (inet_pton(AF_INET, argv[1], &addr2.sin_addr) != 1) {
            perror("inet_pton");
            close(sockfd2);
            close(sockfd);
            return EXIT_FAILURE;
        }

        // Connect to the port.
        if (connect(sockfd2, (struct sockaddr *)&addr2, sizeof(addr2)) == 0) {
            printf("Port %d is open\n", port);
        }

        // Close the socket.
        close(sockfd2);
    }

    // Close the socket.
    close(sockfd);

    return EXIT_SUCCESS;
}