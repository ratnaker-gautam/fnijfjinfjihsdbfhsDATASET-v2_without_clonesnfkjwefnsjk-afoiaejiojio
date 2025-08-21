//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

void decipher_message(const char *message) {
    // For the sake of this exercise, we'll pretend we're decoding
    // a simple Caesar cipher with a shift of 3.
    char deciphered[MAX_BUFFER_SIZE];
    for (int i = 0; message[i] != '\0'; i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            deciphered[i] = (message[i] - 'a' - 3 + 26) % 26 + 'a';
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            deciphered[i] = (message[i] - 'A' - 3 + 26) % 26 + 'A';
        } else {
            deciphered[i] = message[i];
        }
    }
    deciphered[strlen(message)] = '\0';
    printf("Deciphered Message: %s\n", deciphered);
}

void perform_investigation(int new_socket) {
    char buffer[MAX_BUFFER_SIZE];
    int valread;

    valread = read(new_socket, buffer, MAX_BUFFER_SIZE);
    buffer[valread] = '\0'; // Null-terminate the read buffer

    printf("Received Encrypted Message: %s\n", buffer);
    decipher_message(buffer);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Sherlock Holmes is now receiving messages...\n");

    while (1) {
        printf("Waiting for a secret message...\n");

        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        perform_investigation(new_socket);
        close(new_socket);
    }

    return 0;
}