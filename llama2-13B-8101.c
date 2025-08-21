//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

struct port_stat {
    int port;
    int count;
};

void scan_ports(int start, int end) {
    struct port_stat stats[PORT_RANGE];
    int sock, client_sock;
    socklen_t client_len = sizeof(struct sockaddr_in);
    char buffer[1024];

    // Initialize statistics
    for (int i = 0; i < PORT_RANGE; i++) {
        stats[i].port = i;
        stats[i].count = 0;
    }

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Connect to any available host
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(0),
        .sin_addr.s_addr = INADDR_ANY
    };
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Loop through ports and count connections
    for (int i = start; i <= end; i++) {
        // Create client socket
        client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("client socket creation failed");
            continue;
        }

        // Connect to server
        struct sockaddr_in client_addr = {
            .sin_family = AF_INET,
            .sin_port = htons(i),
            .sin_addr.s_addr = INADDR_ANY
        };
        if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
            perror("client connect failed");
            close(client_sock);
            continue;
        }

        // Send request and receive response
        send(client_sock, "Hello, client!", 13, 0);
        recv(client_sock, buffer, 1024, 0);

        // Update statistics
        stats[i].count++;

        // Close client socket
        close(client_sock);
    }

    // Print statistics
    for (int i = 0; i < PORT_RANGE; i++) {
        printf("%d: %d\n", i, stats[i].count);
    }

    // Close server socket
    close(sock);
}

int main() {
    scan_ports(1, 65535);
    return 0;
}