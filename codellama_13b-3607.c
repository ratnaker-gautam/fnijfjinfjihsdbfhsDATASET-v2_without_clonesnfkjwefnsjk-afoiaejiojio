//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: rigorous
/*
 * Example C Network Packet Monitoring Program
 *
 * This program monitors network packets and prints out
 * information about the packets that are received.
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int sock, n, len;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Initialize address structure
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(0);

    // Bind the socket to the address
    if (bind(sock, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        len = sizeof(cliaddr);
        n = recvfrom(sock, buffer, 1024, 0, (struct sockaddr *)&cliaddr, &len);
        if (n < 0) {
            perror("recvfrom failed");
            exit(1);
        }

        printf("Received packet from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));
        printf("Packet contents: %s\n", buffer);
    }

    close(sock);
    return 0;
}