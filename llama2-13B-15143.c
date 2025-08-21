//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock, port, i;
    struct sockaddr_in server_addr;
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0); // any available port
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    // Loop through the port range and perform the scan
    for (i = 1; i <= PORT_RANGE; i++) {
        port = htons(i);
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == 0) {
            // If the connection is successful, send a request and receive a response
            send(sock, "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n", 256, 0);
            recv(sock, buffer, 256, 0);
            printf("Received response from port %d: %s\n", port, buffer);
        } else {
            printf("Connection failed for port %d\n", port);
        }
    }

    // Close the socket
    close(sock);

    return 0;
}