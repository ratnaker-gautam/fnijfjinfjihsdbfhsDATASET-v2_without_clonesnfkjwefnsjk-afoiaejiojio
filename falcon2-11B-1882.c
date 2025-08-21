//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main() {
    int server_fd, conn_fd, num_bytes;
    struct sockaddr_in server_addr, client_addr;

    // Create a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8888);

    // Bind socket to the address
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept a connection
    while (1) {
        conn_fd = accept(server_fd, (struct sockaddr*)&client_addr, (socklen_t*)&num_bytes);
        if (conn_fd < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Receive data from client
        if ((num_bytes = recv(conn_fd, NULL, 0, 0)) < 0) {
            perror("Recv failed");
            exit(EXIT_FAILURE);
        }

        // Send data back to client
        if ((num_bytes = send(conn_fd, "Hello, client!", strlen("Hello, client!"), 0)) < 0) {
            perror("Send failed");
            exit(EXIT_FAILURE);
        }

        // Close the connection
        close(conn_fd);
    }

    // Close the socket
    close(server_fd);
    return 0;
}