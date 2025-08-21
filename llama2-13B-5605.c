//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PORTS 1024

int main(void) {
    int sock, port;
    struct sockaddr_in server;
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_port = htons(1234);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Scan for open ports
    for (port = 1; port <= MAX_PORTS; port++) {
        // Send a SYN packet to the server
        if (send(sock, &port, sizeof(port), 0) < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        // Receive the response
        recv(sock, buffer, 256, 0);

        // Check if the port is open
        if (ntohl(buffer) == port) {
            printf("Port %d is open\n", port);
        }
    }

    // Close the socket
    close(sock);

    return 0;
}