//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket for listening to incoming connections
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Failed to create socket\n");
        return 1;
    }

    // Set up the server's address and port
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);

    // Bind the socket to the address and port
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        printf("Failed to bind socket\n");
        return 1;
    }

    // Listen for incoming connections
    int backlog = 5;
    if (listen(server_socket, backlog) == -1) {
        printf("Failed to listen for connections\n");
        return 1;
    }

    // Accept incoming connections
    printf("Proxy server is listening on port 8080\n");
    for (;;) {
        struct sockaddr_in client_address;
        socklen_t client_address_len = sizeof(client_address);
        int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
        if (client_socket == -1) {
            printf("Failed to accept connection\n");
            continue;
        }

        // Send the client's request to the server
        char buffer[1024];
        read(client_socket, buffer, sizeof(buffer));

        // Connect to the server
        int server_socket2 = socket(AF_INET, SOCK_STREAM, 0);
        if (server_socket2 == -1) {
            printf("Failed to create socket\n");
            return 1;
        }

        struct sockaddr_in server_address2;
        server_address2.sin_family = AF_INET;
        server_address2.sin_addr.s_addr = inet_addr("127.0.0.1");
        server_address2.sin_port = htons(8080);

        if (connect(server_socket2, (struct sockaddr *)&server_address2, sizeof(server_address2)) == -1) {
            printf("Failed to connect to server\n");
            return 1;
        }

        // Send the request to the server
        write(server_socket2, buffer, sizeof(buffer));

        // Read the server's response
        char response[1024];
        read(server_socket2, response, sizeof(response));

        // Send the response back to the client
        write(client_socket, response, sizeof(response));

        // Close the client and server sockets
        close(client_socket);
        close(server_socket2);
    }

    return 0;
}