//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define IP_ADDRESS "127.0.0.1"

int main() {
    int socket_fd, new_socket_fd, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int opt = 1;

    // Create socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == 0) {
        printf("Socket creation failed...\n");
        exit(1);
    }

    // Set options on the socket
    setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    // Fill server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(IP_ADDRESS);
    server_addr.sin_port = htons(PORT);

    // Bind the socket to an address and port
    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Bind failed...\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(socket_fd, 3) < 0) {
        printf("Listen failed...\n");
        exit(1);
    }

    while (1) {
        // Accept a new connection
        addrlen = sizeof(client_addr);
        new_socket_fd = accept(socket_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (new_socket_fd < 0) {
            printf("Accept failed...\n");
            exit(1);
        }

        // Receive data from client
        memset(buffer, 0, BUFFER_SIZE);
        recv(new_socket_fd, buffer, BUFFER_SIZE, 0);

        // Send data back to client
        send(new_socket_fd, buffer, strlen(buffer), 0);

        // Close the socket
        close(new_socket_fd);
    }

    return 0;
}