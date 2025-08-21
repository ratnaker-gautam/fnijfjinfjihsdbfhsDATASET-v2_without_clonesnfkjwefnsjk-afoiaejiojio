//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: satisfied
/*
 * A simple web server in C
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080

void handle_client(int client_socket);

int main(int argc, char **argv) {
    int server_socket, client_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == 0) {
        perror("socket failed");
        exit(1);
    }

    // Set the address to localhost
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&address, (socklen_t *)&addrlen);
        if (client_socket < 0) {
            perror("accept failed");
            exit(1);
        }
        handle_client(client_socket);
    }

    return 0;
}

void handle_client(int client_socket) {
    char buffer[1024] = {0};
    int n = 0;

    // Read the incoming message
    n = read(client_socket, buffer, 1024);
    if (n < 0) {
        perror("read failed");
        exit(1);
    }

    // Print the incoming message
    printf("Client Message: %s\n", buffer);

    // Send the response
    char *response = "HTTP/1.1 200 OK\r\nContent-Length: 13\r\n\r\nHello, World!";
    n = write(client_socket, response, strlen(response));
    if (n < 0) {
        perror("write failed");
        exit(1);
    }

    // Close the client socket
    close(client_socket);
}