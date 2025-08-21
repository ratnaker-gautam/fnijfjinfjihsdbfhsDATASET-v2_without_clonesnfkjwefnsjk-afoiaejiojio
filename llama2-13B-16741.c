//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: safe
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
    char hostname[100];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(0);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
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
        // Create a socket for the current port
        int client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("socket creation failed");
            continue;
        }

        // Connect to the server on the current port
        struct sockaddr_in client_addr;
        client_addr.sin_family = AF_INET;
        client_addr.sin_addr.s_addr = htonl(INADDR_ANY);
        client_addr.sin_port = htons(port);
        if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
            perror("connecting failed");
            close(client_sock);
            continue;
        }

        // Print the open port
        printf("Port %d is open\n", port);

        // Close the socket and move on to the next port
        close(client_sock);
    }

    // Close the listening socket
    close(sock);

    return 0;
}