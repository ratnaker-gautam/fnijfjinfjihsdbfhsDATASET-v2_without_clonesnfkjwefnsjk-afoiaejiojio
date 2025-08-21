//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock, port;
    struct sockaddr_in server;
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(0);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr*) &server, sizeof(server)) < 0) {
        perror("binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, PORT_RANGE) < 0) {
        perror("listening failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    // Loop through the port range and scan for open ports
    for (port = 1; port <= PORT_RANGE; port++) {
        // Connect to the server on the current port
        if (connect(sock, (struct sockaddr*) &server, sizeof(server)) == 0) {
            // If the connection is successful, print the port number
            printf("Port %d is open\n", ntohs(server.sin_port));
        } else {
            // If the connection fails, print an error message
            perror("connection failed");
        }
    }

    // Close the socket
    close(sock);

    return 0;
}