//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock, port, i;
    struct sockaddr_in server_addr;
    char buffer[256];

    if (argc < 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connect failed");
        exit(1);
    }

    // Set up the port range to scan
    for (i = 1; i <= PORT_RANGE; i++) {
        port = htons(i);
        send(sock, &port, sizeof(port), 0);

        // Receive the response from the server
        recv(sock, buffer, 256, 0);

        // Check if the port is open
        if (buffer[0] == 'O') {
            printf("Port %d is open\n", ntohs(port));
        } else {
            printf("Port %d is closed\n", ntohs(port));
        }
    }

    // Close the socket
    close(sock);

    return 0;
}