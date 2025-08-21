//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Introspective: This is a server that reflects back the client's input
int main() {
    // Server setup
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Could not create server socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("Could not bind server socket");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 5) == -1) {
        perror("Could not listen on server socket");
        exit(EXIT_FAILURE);
    }

    // Client handling loop
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("Could not accept client connection");
            continue;
        }

        // Introspective behavior: Echo back client input
        char buffer[1024];
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_received == -1) {
            perror("Could not receive data from client");
            close(client_socket);
            continue;
        }

        if (send(client_socket, buffer, bytes_received, 0) == -1) {
            perror("Could not send data to client");
            close(client_socket);
            continue;
        }

        close(client_socket);
    }

    close(server_socket);
    return 0;
}