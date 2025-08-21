//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock = 0;
    struct sockaddr_in server;
    char buffer[1024];
    int port;

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Error creating socket\n");
        return 1;
    }

    // Set the server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        printf("Error connecting to the server\n");
        return 1;
    }

    // Scan for open ports
    for (port = 1; port <= PORT_RANGE; port++) {
        // Build the socket address
        server.sin_port = htons(port);

        // Send a SYN packet to the server
        if (send(sock, "SYN", 3, 0) < 0) {
            printf("Error sending SYN packet\n");
            continue;
        }

        // Receive the RST packet
        recv(sock, buffer, 1024, 0);

        // Check if the port is open
        if (buffer[0] == 0x13 && buffer[1] == 0x0A) {
            printf("Port %d is open\n", ntohs(server.sin_port));
        }
    }

    // Close the socket
    close(sock);

    return 0;
}