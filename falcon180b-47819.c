//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int socket_fd, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    char buffer[1024];

    // Create socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set options on the socket
    setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to an address and port
    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(socket_fd, 5) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        // Accept a new connection
        client_socket = accept(socket_fd, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (client_socket < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        // Send a welcome message to the client
        send(client_socket, "Welcome to the Medieval Web Server!\r\n", 45, 0);

        // Receive data from the client
        memset(buffer, 0, sizeof(buffer));
        while (1) {
            int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
            if (bytes_received <= 0) {
                break;
            }

            // Echo the received data back to the client
            send(client_socket, buffer, bytes_received, 0);
        }

        // Close the client socket
        close(client_socket);
    }

    return 0;
}