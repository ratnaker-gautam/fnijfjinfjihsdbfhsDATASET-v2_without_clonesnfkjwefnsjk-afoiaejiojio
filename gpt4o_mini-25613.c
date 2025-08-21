//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void decipher_mystery(const char *mystery, char *solution) {
    // Simple Caeser Cipher decoding (shift back by 3)
    for (int i = 0; mystery[i] != '\0'; i++) {
        // Only deciphering alphabet characters
        if (mystery[i] >= 'a' && mystery[i] <= 'z') {
            solution[i] = (mystery[i] - 'a' - 3 + 26) % 26 + 'a';
        } else if (mystery[i] >= 'A' && mystery[i] <= 'Z') {
            solution[i] = (mystery[i] - 'A' - 3 + 26) % 26 + 'A';
        } else {
            solution[i] = mystery[i];
        }
    }
    solution[strlen(mystery)] = '\0'; // Null-terminate the string.
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char solution[BUFFER_SIZE];

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }
    
    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    
    // Setting Up the address struct
    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Accept connections from all interfaces
    address.sin_port = htons(PORT); // Port

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening; allow up to 3 connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Sherlock Holmes is listening on port %d...\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        
        memset(buffer, 0, BUFFER_SIZE);
        read(new_socket, buffer, BUFFER_SIZE);
        
        printf("Received mystery message: %s\n", buffer);
        
        // Decipher the mystery
        decipher_mystery(buffer, solution);
        
        printf("Deciphered message: %s\n", solution);
        
        close(new_socket);
    }
    
    return 0;
}