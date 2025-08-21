//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: satisfied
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
    char buffer[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1234);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    // Loop through the port range and perform the port scan
    for (port = 1; port < PORT_RANGE; port++) {
        // Create a socket for the target port
        int target_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (target_sock < 0) {
            perror("target socket creation failed");
            continue;
        }

        // Set the target address and port
        server_addr.sin_port = htons(port);
        if (connect(target_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connect failed");
            close(target_sock);
            continue;
        }

        // Send a SYN packet to the target port
        char *packet = "Hello, world!";
        send(target_sock, packet, strlen(packet), 0);

        // Receive the response packet
        recv(target_sock, buffer, 1024, 0);

        // Print the response
        printf("Received packet from %d: %s\n", port, buffer);

        // Close the target socket
        close(target_sock);
    }

    // Close the listening socket
    close(sock);

    return 0;
}