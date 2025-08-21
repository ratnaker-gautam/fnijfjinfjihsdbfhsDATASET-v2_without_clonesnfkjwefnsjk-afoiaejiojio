//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define MAX_REQUEST_LENGTH 1024

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    char request_buffer[MAX_REQUEST_LENGTH];
    int request_length;

    // Create a new TCP socket.
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Could not create socket");
        exit(1);
    }

    // Configure the server address.
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address.
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Could not bind socket");
        exit(1);
    }

    // Listen for incoming connections.
    if (listen(server_socket, 5) < 0) {
        perror("Could not listen for connections");
        exit(1);
    }

    // Accept an incoming connection.
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, (socklen_t *)&client_address);
    if (client_socket < 0) {
        perror("Could not accept connection");
        exit(1);
    }

    // Read the request from the client.
    request_length = read(client_socket, request_buffer, MAX_REQUEST_LENGTH);
    if (request_length < 0) {
        perror("Could not read request");
        exit(1);
    }

    // Parse the request.
    char *request_path = strtok(request_buffer, " ");
    char *request_method = strtok(NULL, " ");
    char *request_protocol = strtok(NULL, "\r\n");

    // Prepare the response.
    char response_buffer[MAX_REQUEST_LENGTH];
    sprintf(response_buffer, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, world!</h1>");

    // Send the response to the client.
    write(client_socket, response_buffer, strlen(response_buffer));

    // Close the client socket.
    close(client_socket);

    // Close the server socket.
    close(server_socket);

    return 0;
}