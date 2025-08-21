//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main() {
    // Initialize socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set socket options
    int reuse = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) == -1) {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    // Bind socket to address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5001);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sockfd, (struct sockaddr *) &addr, sizeof(addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Receive data
    char buf[1024];
    while (1) {
        struct sockaddr_in sender;
        socklen_t sender_len = sizeof(sender);
        int n = recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr *) &sender, &sender_len);
        if (n == -1) {
            perror("recvfrom");
            return EXIT_FAILURE;
        }

        // Process data
        printf("Received %d bytes from %s:%d\n", n, inet_ntoa(sender.sin_addr), ntohs(sender.sin_port));
        printf("Data: %s\n", buf);
    }

    // Close socket
    close(sockfd);

    return EXIT_SUCCESS;
}