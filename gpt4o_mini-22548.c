//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void reveal_secret(int new_socket) {
    char *secret_message = "🌌 The secret to the universe is simplicity. 🌌\n";
    send(new_socket, secret_message, strlen(secret_message), 0);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // The Enclave: Create a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        handle_error("Socket failed");
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        handle_error("Set socket options failed");
    }

    // Setting up the heart of the server
    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Bind to any address
    address.sin_port = htons(PORT); // Port number

    // Binding the soul to the spirit
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        handle_error("Bind failed");
    }

    // Summon the ethereal gateway
    if (listen(server_fd, 3) < 0) {
        handle_error("Listen failed");
    }

    printf("🌀 Awaiting arrival of the guests...\n");

    while (1) {
        // The portal opens to a new realm
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            handle_error("Accept failed");
        }

        printf("👻 A guest has arrived!\n");

        // Commence the ancient ritual of communication
        memset(buffer, 0, BUFFER_SIZE);
        int valread = read(new_socket, buffer, BUFFER_SIZE);
        printf("📜 Received message: %s\n", buffer);

        if (strncmp(buffer, "REVEAL", 6) == 0) {
            reveal_secret(new_socket);
        } else {
            char *response = "🚫 Unrecognized command!\n";
            send(new_socket, response, strlen(response), 0);
        }

        // A moment of silence before the farewell
        close(new_socket);
        printf("👋 The guest has left the realm...\n");
    }

    // Send the void; we never reach here.
    return 0;
}