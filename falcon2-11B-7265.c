//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX_REQUEST_LENGTH 10000
#define SERVER_IP "127.0.0.1"

int main() {
    int server_fd, client_fd, num_read;
    char buffer[MAX_REQUEST_LENGTH];
    struct sockaddr_in server_address, client_address;

    // Create socket file descriptors for client and server
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    client_fd = accept(server_fd, (struct sockaddr *)&client_address, &num_read);
    if (client_fd == -1) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Read HTTP request from client
    while ((num_read = recv(client_fd, buffer, MAX_REQUEST_LENGTH, 0)) > 0) {
        // Forward request to server
        if (connect(server_fd, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
            perror("connect failed");
            exit(EXIT_FAILURE);
        }
        if (send(server_fd, buffer, num_read, 0) == -1) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        // Read response from server
        char response[MAX_REQUEST_LENGTH];
        num_read = recv(server_fd, response, MAX_REQUEST_LENGTH, 0);
        if (num_read == -1) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        // Send response back to client
        if (send(client_fd, response, num_read, 0) == -1) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }
    }

    // Clean up
    close(server_fd);
    close(client_fd);
    return 0;
}