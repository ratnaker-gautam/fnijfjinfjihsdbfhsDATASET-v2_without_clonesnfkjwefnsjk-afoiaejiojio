//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    int addrlen = sizeof(client_address);
    char buffer[BUFFER_SIZE];
    int n;

    // Create a TCP server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the server socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_address, addrlen) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept an incoming connection
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &addrlen);
    if (client_socket < 0) {
        perror("accept");
        exit(1);
    }

    // Read data from the client
    while ((n = read(client_socket, buffer, BUFFER_SIZE)) > 0) {
        // Write the data back to the client
        if (write(client_socket, buffer, n) < 0) {
            perror("write");
            exit(1);
        }
    }

    // Close the client socket
    close(client_socket);

    // Close the server socket
    close(server_socket);

    return 0;
}