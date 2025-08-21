//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define PORT_STEPS 10

int main() {
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[1024];
    int count = 0;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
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

    // Enter scanning loop
    for (port = 1; port <= PORT_RANGE; port++) {
        // Connect to target host and port
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("Connecting failed");
            continue;
        }

        // Send request packet
        send(sock, "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n", 28, 0);

        // Receive response packet
        recv(sock, buffer, 1024, 0);

        // Check response code
        if (strstr(buffer, "200 OK") == NULL) {
            count++;
        }

        // Print statistics
        if ((port % PORT_STEPS) == 0) {
            printf("Port %d: %d\n", port, count);
            count = 0;
        }

        // Close connection
        close(sock);
    }

    // Print final statistics
    if (count > 0) {
        printf("Total ports scanned: %d\n", port);
    }

    // Close socket
    close(sock);

    return 0;
}