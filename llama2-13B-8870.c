//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: mathematical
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
    char *host_ip;

    // Initialize socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(0);

    // Bind socket to address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, PORT_RANGE) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connection
    sock = accept(sock, (struct sockaddr *)NULL, NULL);
    if (sock < 0) {
        perror("Accepting failed");
        exit(EXIT_FAILURE);
    }

    // Get host IP address
    host_ip = inet_ntoa(server_addr.sin_addr);

    // Print host IP address and port number
    printf("Connected to %s on port %d\n", host_ip, ntohs(server_addr.sin_port));

    // Close socket
    close(sock);

    return 0;
}