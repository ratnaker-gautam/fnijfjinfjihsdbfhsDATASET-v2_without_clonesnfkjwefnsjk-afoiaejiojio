//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[1024];

    // Initialize socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(0);

    // Bind socket to address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, PORT_RANGE) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        // Accept incoming connection
        if ((port = accept(sock, NULL, NULL)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Get address and port of incoming connection
        getpeername(port, (struct sockaddr *)&server_addr, sizeof(server_addr));

        // Print address and port of incoming connection
        printf("Incoming connection from %s on port %d\n",
               inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

        // Read data from incoming connection
        read(port, buffer, 1024);

        // Print received data
        printf("Received data: %s\n", buffer);

        // Close incoming connection
        close(port);
    }

    return 0;
}