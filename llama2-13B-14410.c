//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock, port;
    struct sockaddr_in server;
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Set the address and port number
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        return 1;
    }

    // Print the server's address and port number
    printf("Connected to %s on port %d\n", inet_ntoa(server.sin_addr), ntohs(server.sin_port));

    // Scan the port range
    for (port = 1; port <= PORT_RANGE; port++) {
        // Create a socket for the target port
        int target_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (target_sock < 0) {
            perror("Socket creation failed");
            continue;
        }

        // Set the target address and port number
        server.sin_port = htons(port);
        if (connect(target_sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
            perror("Connection failed");
            close(target_sock);
            continue;
        }

        // Print the target address and port number
        printf("Found %s on port %d\n", inet_ntoa(server.sin_addr), ntohs(server.sin_port));

        // Close the socket
        close(target_sock);
    }

    // Close the connection
    close(sock);

    return 0;
}