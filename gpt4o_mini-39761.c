//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define KEY 'K' // Simple key for XOR Encryption

// Function to perform XOR encryption/decryption
void xor_encrypt_decrypt(char *input, char *output) {
    for (int i = 0; input[i] != '\0'; i++) {
        output[i] = input[i] ^ KEY;
    }
    output[strlen(input)] = '\0'; // Null-terminate the output string
}

// Server function
void start_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char encrypted[BUFFER_SIZE];

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setting socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Defining the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Waiting for a connection...\n");

    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted\n");

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_read = read(new_socket, buffer, BUFFER_SIZE);

        if (bytes_read <= 0) {
            printf("Client disconnected or error occurred\n");
            close(new_socket);
            break;
        }

        printf("Received: %s\n", buffer);
        xor_encrypt_decrypt(buffer, encrypted);

        printf("Encrypted response: %s\n", encrypted);
        send(new_socket, encrypted, strlen(encrypted), 0);
    }

    close(server_fd);
}

// Client function
void start_client(const char *server_ip) {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char *message = "Hello from client";
    char buffer[BUFFER_SIZE] = {0};
    char encrypted[BUFFER_SIZE];

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, server_ip, &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address/ Address not supported \n");
        return;
    }

    // Connect to server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection failed \n");
        return;
    }

    xor_encrypt_decrypt(message, encrypted);
    send(sock, encrypted, strlen(encrypted), 0);
    printf("Sent: %s\n", encrypted);

    int bytes_read = read(sock, buffer, BUFFER_SIZE);
    buffer[bytes_read] = '\0'; // Null-terminate the received string
    xor_encrypt_decrypt(buffer, message); // Decrypting the response

    printf("Received decrypted response: %s\n", message);
    close(sock);
}

int main(int argc, char const *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <server_ip>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    // Child process runs the server
    if (pid == 0) {
        start_server();
    } 
    // Parent process runs the client
    else {
        sleep(1); // Sleep to ensure server starts before client
        start_client(argv[1]);
        wait(NULL); // Wait for the server process
    }

    return 0;
}