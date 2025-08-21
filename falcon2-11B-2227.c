//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: cheerful
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addr_len = sizeof(struct sockaddr_in);

    // Create a socket for the server
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error: Failed to create socket\n");
        return 1;
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);

    // Bind the socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_addr, addr_len) == -1) {
        printf("Error: Failed to bind socket\n");
        return 1;
    }

    // Start listening for incoming connections
    if (listen(server_socket, 5) == -1) {
        printf("Error: Failed to start listening\n");
        return 1;
    }

    // Accept incoming connections
    printf("Waiting for incoming connections...\n");
    while (1) {
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addr_len)) == -1) {
            printf("Error: Failed to accept connection\n");
            return 1;
        }

        // Read data from the client
        char buffer[256];
        if (read(client_socket, buffer, sizeof(buffer)) == -1) {
            printf("Error: Failed to read from client\n");
            return 1;
        }

        // Send data back to the client
        write(client_socket, buffer, sizeof(buffer));

        // Close the connection
        close(client_socket);
    }

    return 0;
}