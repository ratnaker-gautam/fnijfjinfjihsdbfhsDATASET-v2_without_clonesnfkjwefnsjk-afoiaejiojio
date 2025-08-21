//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: Ken Thompson
/*
 * Network Packet Monitoring Program
 * By Ken Thompson
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
#include <netdb.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in servaddr;
    struct sockaddr_in cliaddr;
    char buffer[1024];
    int n;

    // Create a UDP socket
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(1234);

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        // Accept an incoming connection
        socklen_t clilen = sizeof(cliaddr);
        int newsock = accept(sock, (struct sockaddr *)&cliaddr, &clilen);
        if (newsock < 0) {
            perror("accept");
            exit(1);
        }

        // Receive data from the client
        n = recv(newsock, buffer, 1024, 0);
        if (n < 0) {
            perror("recv");
            exit(1);
        }

        // Print the received data
        printf("Received %d bytes from %s:%d\n", n, inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        // Send data back to the client
        n = send(newsock, buffer, n, 0);
        if (n < 0) {
            perror("send");
            exit(1);
        }

        // Close the socket
        close(newsock);
    }

    return 0;
}