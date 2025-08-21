//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT_RANGE_START 1
#define PORT_RANGE_END 65535
#define TIMEOUT_SECONDS 1

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <target IP address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *target_ip = argv[1];
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket options
    int timeout = TIMEOUT_SECONDS;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));

    // Set the target IP and port
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(target_ip);
    for (int port = PORT_RANGE_START; port <= PORT_RANGE_END; port++) {
        servaddr.sin_port = htons(port);

        // Connect to the server
        if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == 0) {
            printf("Port %d is open!\n", port);
        }
        close(sockfd);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}