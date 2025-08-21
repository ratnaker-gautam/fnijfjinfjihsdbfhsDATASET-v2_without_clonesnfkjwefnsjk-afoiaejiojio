//GEMINI-pro DATASET v1.0 Category: Networking ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Setup the server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return 1;
    }

    // Setup the server address
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(12345);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("bind");
        close(server_socket);
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) == -1) {
        perror("listen");
        close(server_socket);
        return 1;
    }

    // Accept incoming connections
    int client_socket;
    while ((client_socket = accept(server_socket, NULL, NULL)) != -1) {
        // Handle the client connection
        char buffer[256];
        int bytes_received;
        while ((bytes_received = recv(client_socket, buffer, sizeof(buffer), 0)) > 0) {
            // Send the data back to the client
            if (send(client_socket, buffer, bytes_received, 0) == -1) {
                perror("send");
                close(client_socket);
                break;
            }
        }

        // Close the client connection
        close(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}