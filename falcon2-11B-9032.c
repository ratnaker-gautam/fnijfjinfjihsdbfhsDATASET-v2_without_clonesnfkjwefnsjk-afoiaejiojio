//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080

void handle_client(int client_socket) {
    char buffer[1024];
    int bytes_read;

    // Read from client
    bytes_read = recv(client_socket, buffer, sizeof(buffer), 0);
    if (bytes_read <= 0) {
        printf("Client disconnected.\n");
        return;
    }

    printf("Received from client: %s\n", buffer);

    // Send response
    char response[1024];
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body>Hello, World!</body></html>");
    bytes_read = send(client_socket, response, strlen(response), 0);
    if (bytes_read <= 0) {
        printf("Error sending response.\n");
        return;
    }

    // Close connection
    close(client_socket);
}

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_address_length;
    int yes = 1;

    // Create server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        printf("Error creating server socket.\n");
        return 1;
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        printf("Error binding socket.\n");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        printf("Error listening for connections.\n");
        return 1;
    }

    printf("Server listening on port %d.\n", PORT);

    // Accept incoming connections
    while (1) {
        client_address_length = sizeof(client_address);
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
        if (client_socket < 0) {
            printf("Error accepting connection.\n");
            continue;
        }

        handle_client(client_socket);
    }

    return 0;
}