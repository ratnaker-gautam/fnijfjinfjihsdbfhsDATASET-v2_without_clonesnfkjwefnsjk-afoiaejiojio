//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock, port;
    struct sockaddr_in server;
    char buffer[1024];

    if (argc < 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        return 2;
    }

    // Set the IP address and port number
    server.sin_family = AF_INET;
    server.sin_port = htons(0); // random port
    inet_pton(AF_INET, argv[1], &server.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect failed");
        return 3;
    }

    // Scan the port range
    for (port = 1; port <= PORT_RANGE; port++) {
        // Send a SYN packet to the server
        if (send(sock, "A", 1, 0) < 0) {
            perror("send failed");
            continue;
        }

        // Receive the response
        recv(sock, buffer, 1024, 0);

        // Check if the port is open
        if (strstr(buffer, "open") != NULL) {
            printf("Port %d is open\n", ntohs(server.sin_port));
        }
    }

    // Close the socket
    close(sock);

    return 0;
}