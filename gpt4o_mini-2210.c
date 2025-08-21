//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <openssl/aes.h>

#define PORT 8080
#define BUF_SIZE 1024
#define KEY "mysecretkey1234"  // 16-byte secret key for AES

void encrypt(const unsigned char *input, unsigned char *output) {
    AES_KEY encryptKey;
    AES_set_encrypt_key((const unsigned char *)KEY, 128, &encryptKey);
    AES_encrypt(input, output, &encryptKey);
}

void handle_client(int new_socket) {
    unsigned char buffer[BUF_SIZE] = {0};
    unsigned char encrypted_output[BUF_SIZE] = {0};
    
    read(new_socket, buffer, BUF_SIZE);
    printf("Original message from client: %s\n", buffer);
    
    encrypt(buffer, encrypted_output);
    
    printf("Encrypted message to client: ");
    for (int i = 0; i < 16; i++) {
        printf("%02x", encrypted_output[i]);
    }
    printf("\n");
    
    send(new_socket, encrypted_output, 16, 0);
    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failure");
        exit(EXIT_FAILURE);
    }
    
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failure");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failure");
        exit(EXIT_FAILURE);
    }
    
    printf("Server is listening on port %d...\n", PORT);
    
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failure");
            exit(EXIT_FAILURE);
        }

        handle_client(new_socket);
    }

    return 0;
}