//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024
#define PORT 8080

// Function to encrypt and decrypt messages
void simple_cipher(char *message, int shift) {
    for (int i = 0; message[i] != '\0'; i++) {
        message[i] = message[i] + shift; // Simple Caesar Cipher
    }
}

int main() {
    int server_fd, new_socket, clients[MAX_CLIENTS], activity, i, valread, sd;
    int max_sd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    // Initializing clients array to 0
    for (i = 0; i < MAX_CLIENTS; i++) {
        clients[i] = 0;
    }

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Setting up the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Main server loop
    while (1) {
        // Resetting activity count and max SD
        max_sd = server_fd;
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(server_fd, &readfds);

        // Adding child sockets to the set
        for (i = 0; i < MAX_CLIENTS; i++) {
            sd = clients[i];
            if (sd > 0)
                FD_SET(sd, &readfds);
            if (sd > max_sd)
                max_sd = sd;
        }

        activity = select(max_sd + 1, &readfds, NULL, NULL, NULL);

        // If something happened on the master socket
        if (FD_ISSET(server_fd, &readfds)) {
            if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
                perror("accept");
                exit(EXIT_FAILURE);
            }

            // Adding new socket to array of sockets
            for (i = 0; i < MAX_CLIENTS; i++) {
                if (clients[i] == 0) {
                    clients[i] = new_socket;
                    printf("Adding new client on socket %d\n", new_socket);
                    break;
                }
            }
        }

        // Check all clients for incoming messages
        for (i = 0; i < MAX_CLIENTS; i++) {
            sd = clients[i];

            if (FD_ISSET(sd, &readfds)) {
                valread = read(sd, buffer, BUFFER_SIZE);
                if (valread == 0) {
                    // Client disconnected
                    getpeername(sd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
                    printf("Client disconnected: %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));
                    close(sd);
                    clients[i] = 0;
                } else {
                    buffer[valread] = '\0';
                    printf("Received message: %s\n", buffer);
                    
                    // Decrypt and respond
                    simple_cipher(buffer, -3);  // Decrypting using a shift of -3
                    char response[BUFFER_SIZE];
                    sprintf(response, "Server response: %s\n", buffer);
                    send(sd, response, strlen(response), 0);
                }
            }
        }
    }
    return 0;
}