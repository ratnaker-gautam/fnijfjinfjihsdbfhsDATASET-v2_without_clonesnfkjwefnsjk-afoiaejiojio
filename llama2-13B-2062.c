//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOST_LEN 100

int main() {
    int sock, port;
    struct sockaddr_in server_addr;
    char host_buf[MAX_HOST_LEN];
    char *host;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Print the server's address and port
    printf("Connected to %s on port %d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

    // Scan for open ports on the target host
    for (port = 1; port <= PORT_RANGE; port++) {
        // Create a sockaddr structure for the target host and port
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

        // Send a SYN packet to the target host and port
        if (send(sock, "SYN", 3, 0) < 0) {
            perror("send failed");
            continue;
        }

        // Wait for a response (i.e., a SYN-ACK packet)
        if (recv(sock, NULL, 0, 0) < 0) {
            perror("recv failed");
            continue;
        }

        // Receive the SYN-ACK packet
        char buffer[1024];
        recv(sock, buffer, 1024, 0);

        // Check if the port is open
        if (buffer[0] == 0x13 && buffer[1] == 0x00) {
            printf("Port %d is open on %s\n", port, inet_ntoa(server_addr.sin_addr));
        }
    }

    // Close the socket
    close(sock);

    return 0;
}