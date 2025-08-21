//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT_RANGE 1024

int main(void) {
    int sock, port;
    struct sockaddr_in server_addr;
    char hostname[100];

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the port range
    port = getrand(PORT_RANGE);

    // Print the port range
    printf("Scanning ports %d to %d...\n", port, port + PORT_RANGE - 1);

    // Set the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Print the server's address and port
    printf("Connected to %s on port %d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

    // Close the socket
    close(sock);

    return 0;
}

// Get a random port number within the given range
int getrand(int range) {
    return range * (rand() / (RAND_MAX / range));
}