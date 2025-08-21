//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CONNECTIONS 5

int main() {
    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the address and port the server will listen on
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address and port
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("bind");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CONNECTIONS) == -1) {
        perror("listen");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Main loop: accept incoming connections and handle requests
    while (1) {
        // Accept an incoming connection
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            close(client_socket);
            continue;
        }

        // Handle the request
        char request[1024];
        memset(request, 0, sizeof(request));
        int bytes_received = recv(client_socket, request, sizeof(request), 0);
        if (bytes_received == -1) {
            perror("recv");
            close(client_socket);
            continue;
        }

        // Check if it's a GET request
        if (strncmp(request, "GET /", 5) == 0) {
            // Send a response
            char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, world!</h1>";
            int bytes_sent = send(client_socket, response, sizeof(response), 0);
            if (bytes_sent == -1) {
                perror("send");
            }
        }

        // Close the client socket
        close(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return EXIT_SUCCESS;
}