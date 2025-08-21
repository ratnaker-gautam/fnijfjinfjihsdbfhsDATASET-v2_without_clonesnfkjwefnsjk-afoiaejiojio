//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024
#define MAX_CLIENTS 5

// Function to encode a message using bitwise operations
unsigned int encode_message(unsigned int msg) {
    return msg ^ 0xABCD; // XOR with a constant to encode
}

// Function to decode a message using bitwise operations
unsigned int decode_message(unsigned int msg) {
    return msg ^ 0xABCD; // XOR with the same constant to decode
}

int main() {
    int server_fd, new_socket, valread;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    unsigned int buffer[BUF_SIZE];
    int client_count = 0;

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Binding the socket
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    // Accept multiple clients
    while (client_count < MAX_CLIENTS) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Client %d connected.\n", client_count + 1);
        unsigned int msg;

        // Receiving encoded message from client
        valread = read(new_socket, &msg, sizeof(msg));
        if (valread > 0) {
            unsigned int decoded_msg = decode_message(msg);
            printf("Received encoded message from client %d: %u\n", client_count + 1, msg);
            printf("Decoded message: %u\n", decoded_msg);
        }

        // Close the socket for each client
        close(new_socket);
        client_count++;
    }

    // Closing the server socket
    close(server_fd);
    printf("Server closed.\n");
    return 0;
}