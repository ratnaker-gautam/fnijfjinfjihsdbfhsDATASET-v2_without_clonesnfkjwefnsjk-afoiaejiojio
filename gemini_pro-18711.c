//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    // Create a socket.
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return -1;
    }

    // Set up the socket address structure.
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address.
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return -1;
    }

    // Listen for incoming connections.
    if (listen(server_socket, 10) == -1) {
        perror("listen");
        return -1;
    }

    // Accept incoming connections.
    int client_socket;
    while ((client_socket = accept(server_socket, NULL, NULL)) != -1) {
        // Handle the client request.
        char request[1024];
        ssize_t num_bytes_read = recv(client_socket, request, sizeof(request), 0);
        if (num_bytes_read == -1) {
            perror("recv");
            continue;
        }

        // Parse the request.
        char *method = strtok(request, " ");
        char *path = strtok(NULL, " ");
        char *http_version = strtok(NULL, "\r\n");

        // Send the response.
        char response[1024];
        sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, world!</h1></body></html>");
        ssize_t num_bytes_sent = send(client_socket, response, strlen(response), 0);
        if (num_bytes_sent == -1) {
            perror("send");
            continue;
        }

        // Close the client socket.
        close(client_socket);
    }

    // Close the server socket.
    close(server_socket);

    return 0;
}