//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Prepare the address structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    int addr_len = sizeof(server_addr);

    // Bind the socket to the address
    if (bind(socket_fd, (struct sockaddr *)&server_addr, addr_len) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(socket_fd, 3) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept a connection
        int client_fd = accept(socket_fd, NULL, NULL);
        if (client_fd == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Read data from the client
        char buffer[1024];
        if (read(client_fd, buffer, sizeof(buffer)) == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        // Write data back to the client
        write(client_fd, buffer, sizeof(buffer));

        // Close the connection
        close(client_fd);
    }

    return 0;
}