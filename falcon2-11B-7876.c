//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

#define PORT 8080

int main() {
    int server_fd, new_socket;
    struct sockaddr_in server_address, client_address;
    int addr_len = sizeof(client_address);

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind socket to a port
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    if (bind(server_fd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(server_fd, 5);

    while (1) {
        // Accept connection
        new_socket = accept(server_fd, (struct sockaddr*)&client_address, &addr_len);
        if (new_socket < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Receive data from client
        char buffer[1024];
        memset(buffer, '\0', sizeof(buffer));
        recv(new_socket, buffer, sizeof(buffer), 0);

        // Send data to client
        send(new_socket, "Received your message.\n", strlen("Received your message.\n"), 0);

        // Close connection
        close(new_socket);
    }

    return 0;
}