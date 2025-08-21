//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080

// Define the function to handle incoming connections
void handle_connection(int client_socket) {
    char buffer[256];

    // Receive the request from the client
    int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
    printf("Received %d bytes: %s\n", bytes_received, buffer);

    // Send a response back to the client
    send(client_socket, "HTTP/1.1 200 OK\r\n\r\nHello, World!", 35, 0);

    // Close the connection
    close(client_socket);
}

// Define the main function
int main(int argc, char *argv[]) {
    // Initialize variables
    int listen_socket, client_socket, portno;
    struct sockaddr_in server_address;
    struct hostent *server;

    // Create the socket
    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    // Set up the server address
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(listen_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    // Start listening for incoming connections
    if (listen(listen_socket, 5) < 0) {
        perror("Listen failed");
        exit(1);
    }

    // Accept incoming connections and handle them
    while (1) {
        client_socket = accept(listen_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Accept failed");
            exit(1);
        }
        handle_connection(client_socket);
    }

    // Close the socket
    close(listen_socket);
    return 0;
}