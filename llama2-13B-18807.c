//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_SERVER_LEN 2048

// Declare our custom socket types, because why not?
typedef int sock_t;
typedef struct {
    int num_of_fries;
    char* order_message;
} client_t;

// Function to handle client connections
void handle_client(sock_t client_socket) {
    char buffer[1024];
    int bytes_read;

    // Read the client's order message
    printf("Client: %s\n", buffer);
    bytes_read = read(client_socket, buffer, 1024);
    if (bytes_read < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Check if the client wants fries with that
    if (strstr(buffer, "fries with that") != NULL) {
        printf("Server: Sure thing! Would you like ketchup or ranch?\n");
        // Wait for the client's response
        printf("Client: %s\n", buffer);
        bytes_read = read(client_socket, buffer, 1024);
        if (bytes_read < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }
        // Add the fries to the order
        printf("Server: Alright, I've added fries to your order. Your total is %d\n", (int)strtol(buffer, NULL, 10));
    } else {
        printf("Server: Sorry, no fries with that. Would you like a drink?\n");
    }
}

// Function to handle server listen and accept
void listen_and_accept(int port) {
    sock_t listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_address = {
        .sin_family = AF_INET,
        .sin_port = htons(port),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(listen_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_socket, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server: Listening on port %d...\n", port);

    while (1) {
        sock_t client_socket = accept(listen_socket, NULL, NULL);
        handle_client(client_socket);
        close(client_socket);
    }
}

int main() {
    // Set up our custom socket types
    typedef struct {
        int num_of_fries;
        char* order_message;
    } client_t;

    // Set up our server socket
    sock_t server_socket = socket(AF_INET, SOCK_STREAM, 0);

    // Set up our server address
    struct sockaddr_in server_address = {
        .sin_family = AF_INET,
        .sin_port = htons(4242),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind our server socket to our server address
    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(server_socket, 3);

    // Handle client connections
    while (1) {
        handle_client(accept(server_socket, NULL, NULL));
    }

    return 0;
}