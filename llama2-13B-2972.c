//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock, port, i, j;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    if (argc < 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        return 0;
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set the IP address and port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1234);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connection failed");
        exit(1);
    }

    // Send a request to the server
    send(sock, "HELLO, WORLD!", 12, 0);

    // Receive a response from the server
    recv(sock, buffer, 256, 0);

    // Print the received response
    printf("Received response: %s\n", buffer);

    // Close the socket
    close(sock);

    // Scan for open ports on the target machine
    for (i = 1; i < 65536; i++) {
        port = htons(i);
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = port;
        inet_pton(AF_INET, "192.168.1.1", &client_addr.sin_addr);

        // Create a socket
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket creation failed");
            continue;
        }

        // Connect to the target machine on the specified port
        if (connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
            perror("connection failed");
            close(sock);
            continue;
        }

        // Send a request to the target machine
        send(sock, "HELLO, WORLD!", 12, 0);

        // Receive a response from the target machine
        recv(sock, buffer, 256, 0);

        // Print the received response
        printf("Received response from port %d: %s\n", ntohs(port), buffer);

        // Close the socket
        close(sock);
    }

    return 0;
}