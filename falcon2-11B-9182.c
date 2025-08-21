//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>

int main() {
    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address structure
    struct sockaddr_in server_address;
    memset((char*)&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8888);

    // Bind the socket to the address
    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Error listening on socket");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0) {
        perror("Error accepting connection");
        exit(EXIT_FAILURE);
    }

    // Receive data from the client
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    int n = recv(client_socket, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("Error receiving data");
        exit(EXIT_FAILURE);
    }
    printf("Received: %s\n", buffer);

    // Send data to the client
    send(client_socket, "Hello, client!\n", strlen("Hello, client!") + 1, 0);

    // Close the socket
    close(client_socket);
    close(server_socket);

    return 0;
}