//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

// Create a simple echo server in the realm of sockets
#define PORT 8080
#define BUF_SIZE 1024

void start_echo_server() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    int opt = 1;
    socklen_t addrlen = sizeof(address);
    char buffer[BUF_SIZE];

    // Flourishing server socket creation
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("🌌 Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Set options to reuse the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("🛡️ Set socket options error");
        exit(EXIT_FAILURE);
    }

    // Family, port, and IP address settings
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("🗝️ Binding failed");
        exit(EXIT_FAILURE);
    }

    // Awaiting callers with grace
    if (listen(server_fd, 3) < 0) {
        perror("📞 Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("🎉 Echo server started! Listening on port %d...\n", PORT);

    // Await client affection
    while (1) {
        // Mystical connection absorption
        if ((client_fd = accept(server_fd, (struct sockaddr *)&address, &addrlen)) < 0) {
            perror("💔 Accept failed");
            continue; // Continue on failure
        }

        printf("✨ Connection established with client! 🌍\n");

        while (1) {
            // Music of bytes received
            memset(buffer, 0, sizeof(buffer));
            int read_bytes = read(client_fd, buffer, BUF_SIZE);
            if (read_bytes <= 0) {
                printf("🔚 Client has disconnected.\n");
                close(client_fd);
                break; // Break if client disconnects
            }

            printf("💬 Received: %s", buffer);

            // Echoing back with joy
            send(client_fd, buffer, read_bytes, 0);
            printf("🔄 Echoed back: %s", buffer);
        }
    }

    // The grand exit
    close(server_fd);
}

int main() {
    // The curtain raises, the show begins
    start_echo_server();
    return 0;
}