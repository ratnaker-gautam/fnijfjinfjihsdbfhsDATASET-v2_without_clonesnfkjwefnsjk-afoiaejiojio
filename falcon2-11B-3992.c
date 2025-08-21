//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/tcp.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

// Function to monitor network packets
void monitor_packets() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Get local IP address
    struct sockaddr_in sin;
    sin.sin_family = AF_INET;
    sin.sin_addr.s_addr = htonl(INADDR_ANY);
    sin.sin_port = htons(0); // Any port

    if (bind(sock, (struct sockaddr *)&sin, sizeof(sin)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Read data from client
    char buffer[1024];
    while (1) {
        int num_bytes = recv(client_sock, buffer, sizeof(buffer), 0);
        if (num_bytes < 0) {
            perror("recv");
            exit(EXIT_FAILURE);
        }

        printf("Received %d bytes: %s\n", num_bytes, buffer);
    }
}

int main() {
    // Monitor network packets
    monitor_packets();

    return 0;
}