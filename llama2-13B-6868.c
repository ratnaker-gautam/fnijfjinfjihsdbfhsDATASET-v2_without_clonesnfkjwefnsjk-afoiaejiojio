//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT_RANGE 1024

int main() {
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0); // Any available port
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Port scanner listening...\n");

    // Loop through the port range and perform the scan
    for (port = 1; port < PORT_RANGE; port++) {
        // Connect to the server on the current port
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("Connection failed");
            continue;
        }

        // Send a request to the server
        send(sock, "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n", 1024, 0);

        // Receive the response from the server
        recv(sock, buffer, 1024, 0);

        // Check if the response is a valid HTTP response
        if (strstr(buffer, "HTTP/1.1") == NULL) {
            printf("Port %d is not open\n", ntohs(port));
        } else {
            printf("Port %d is open\n", ntohs(port));
        }

        // Close the connection
        close(sock);
    }

    return 0;
}