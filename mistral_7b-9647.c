//MISTRAL-7B DATASET v1.0 Category: Intrusion detection system ; Style: safe
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define MAXLINE 1024
#define BLOCK_SIZE 64

bool is_valid_packet(const uint8_t *packet, size_t len) {
    // Implement your intrusion detection logic here
    // For simplicity, let's just check if the packet length is valid
    return len >= 20 && len <= 60;
}

void process_packet(const uint8_t *packet, size_t len, int client_fd) {
    // Your custom packet processing logic here
    printf("Received packet of size %zu from client %d:\n", len, client_fd);
    fwrite(packet, len, 1, stdout);
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[MAXLINE];

    // Create a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt,
                   sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (true) {
        // Accept an incoming connection
        if ((client_fd = accept(server_fd, (struct sockaddr *)&address,
                                (socklen_t *)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Accepted connection from client %d\n", client_fd);

        while (true) {
            memset(buffer, 0, MAXLINE);
            ssize_t recv_len = recv(client_fd, buffer, MAXLINE, 0);

            if (recv_len <= 0) {
                // Connection closed or error
                close(client_fd);
                break;
            }

            const uint8_t *packet = (const uint8_t *)buffer;
            size_t packet_len = recv_len;

            // Check if the packet is valid
            if (!is_valid_packet(packet, packet_len)) {
                printf("Invalid packet received from client %d\n", client_fd);
                close(client_fd);
                break;
            }

            // Process the valid packet
            process_packet(packet, packet_len, client_fd);
        }
    }

    return 0;
}