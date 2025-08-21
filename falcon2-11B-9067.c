//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a TCP socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Prepare server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind socket to the address
    int bind_result = bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address));
    if (bind_result < 0) {
        perror("Error binding socket");
        return 1;
    }

    // Listen for incoming connections
    listen(server_socket, 5);

    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);

    // Accept new client connection
    int client_socket = accept(server_socket, (struct sockaddr *) &client_address, &client_len);
    if (client_socket < 0) {
        perror("Error accepting client");
        return 1;
    }

    // Receive message from client
    char buffer[1024];
    int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
    if (bytes_received < 0) {
        perror("Error receiving message");
        close(client_socket);
        return 1;
    }

    // Print received message
    printf("Received message from client: %s\n", buffer);

    // Send message back to client
    send(client_socket, "Hello, client!", sizeof("Hello, client!"), 0);

    // Close client connection
    close(client_socket);

    return 0;
}