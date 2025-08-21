//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

// Function to encode a message by shifting letters
void encodeMessage(const char *message, char *encodedMessage, int shift) {
    for (int i = 0; message[i] != '\0'; i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            encodedMessage[i] = ((message[i] - 'a' + shift) % 26) + 'a';
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            encodedMessage[i] = ((message[i] - 'A' + shift) % 26) + 'A';
        } else {
            encodedMessage[i] = message[i]; // Non-alphabetic characters remain unchanged
        }
    }
}

// Function to decode a message by reversing the shift
void decodeMessage(const char *encodedMessage, char *decodedMessage, int shift) {
    for (int i = 0; encodedMessage[i] != '\0'; i++) {
        if (encodedMessage[i] >= 'a' && encodedMessage[i] <= 'z') {
            decodedMessage[i] = ((encodedMessage[i] - 'a' - shift + 26) % 26) + 'a';
        } else if (encodedMessage[i] >= 'A' && encodedMessage[i] <= 'Z') {
            decodedMessage[i] = ((encodedMessage[i] - 'A' - shift + 26) % 26) + 'A';
        } else {
            decodedMessage[i] = encodedMessage[i]; // Non-alphabetic characters remain unchanged
        }
    }
}

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char encodedMessage[BUFFER_SIZE] = {0};
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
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

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);
    
    // Accept a connection from client and create a new socket
    if ((client_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Read a message from client
    read(client_fd, buffer, BUFFER_SIZE);
    printf("Received message: %s\n", buffer);

    // Encode the message
    encodeMessage(buffer, encodedMessage, 3);
    printf("Encoded message: %s\n", encodedMessage);
    
    // Send the encoded message back to client
    send(client_fd, encodedMessage, strlen(encodedMessage), 0);
    printf("Encoded message sent to client.\n");

    // Cleanup
    close(client_fd);
    close(server_fd);
    return 0;
}

// Client Code
void clientCode() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char *message = "Hello, World!";
    char buffer[BUFFER_SIZE] = {0};

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address/ Address not supported \n");
        return;
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection Failed \n");
        return;
    }

    // Send the message
    send(sock, message, strlen(message), 0);
    printf("Message sent to server: %s\n", message);
    
    // Read the encoded message from server
    read(sock, buffer, BUFFER_SIZE);
    printf("Received encoded message from server: %s\n", buffer);

    // Decode the received message
    char decodedMessage[BUFFER_SIZE] = {0};
    decodeMessage(buffer, decodedMessage, 3);
    printf("Decoded message: %s\n", decodedMessage);

    // Cleanup
    close(sock);
}