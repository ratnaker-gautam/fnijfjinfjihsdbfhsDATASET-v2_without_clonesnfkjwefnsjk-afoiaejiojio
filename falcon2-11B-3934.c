//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: romantic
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
    int server_fd, client_fd, status, bytes_read, bytes_sent;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // default port for HTTP
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // localhost

    // Bind socket to server address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding to socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    while (1) {
        // Accept a new client connection
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t*)&bytes_read)) < 0) {
            perror("Error accepting client connection");
            exit(1);
        }

        // Read data from client
        bytes_read = read(client_fd, buffer, sizeof(buffer));
        if (bytes_read < 0) {
            perror("Error reading from client");
            exit(1);
        }

        // Write data to server
        bytes_sent = write(server_fd, buffer, bytes_read);
        if (bytes_sent < 0) {
            perror("Error writing to server");
            exit(1);
        }

        // Send response back to client
        if ((bytes_read = read(server_fd, buffer, sizeof(buffer))) < 0) {
            perror("Error reading from server");
            exit(1);
        }

        bytes_sent = write(client_fd, buffer, bytes_read);
        if (bytes_sent < 0) {
            perror("Error writing to client");
            exit(1);
        }

        // Close client connection
        close(client_fd);
    }

    return 0;
}