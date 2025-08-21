//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main() {
    // Create socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("socket creation failed");
        return 1;
    }

    // Create a structure for the server socket
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket to a specific address and port
    if (bind(socket_fd, (struct sockaddr*) &server_address, sizeof(server_address)) < 0) {
        perror("bind failed");
        return 1;
    }

    // Start listening for incoming connections
    if (listen(socket_fd, 3) < 0) {
        perror("listen");
        return 1;
    }

    char buffer[256];
    while (1) {
        // Accept the incoming connection
        int client_socket = accept(socket_fd, NULL, NULL);
        if (client_socket < 0) {
            perror("accept");
            continue;
        }

        // Receive the request from the client
        bzero(buffer, 256);
        int bytes_read = recv(client_socket, buffer, 256, 0);
        if (bytes_read < 0) {
            perror("recv");
            close(client_socket);
            continue;
        }

        // Send the response back to the client
        send(client_socket, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\nHello World!", 57, 0);
        close(client_socket);
    }

    close(socket_fd);
    return 0;
}