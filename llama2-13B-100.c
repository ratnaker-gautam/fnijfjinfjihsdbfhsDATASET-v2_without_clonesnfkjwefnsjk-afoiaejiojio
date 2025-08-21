//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Send a SYN packet to the server
    send(sock, "SYN", 3, 0);

    // Receive the SYN-ACK packet from the server
    recv(sock, buffer, 256, 0);

    // Extract the server's port number
    port = ntohs(buffer);

    // Print the discovered port number
    printf("Port %d is open\n", port);

    // Close the socket
    close(sock);

    // Iterate over the port range and perform the scan
    for (int i = 1; i <= PORT_RANGE; i++) {
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket creation failed");
            exit(EXIT_FAILURE);
        }

        server_addr.sin_port = htons(i);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connection failed");
            exit(EXIT_FAILURE);
        }

        send(sock, "SYN", 3, 0);

        recv(sock, buffer, 256, 0);

        port = ntohs(buffer);

        printf("Port %d is open\n", port);

        close(sock);
    }

    return 0;
}