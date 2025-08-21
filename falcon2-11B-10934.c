//Falcon2-11B DATASET v1.0 Category: Networking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define SERVER_PORT 8080

int main() {
    int server_socket, new_socket, bytes_received;
    struct sockaddr_in server_address, client_address;
    socklen_t client_address_size;

    // Create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // Create a server address/port structure
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(SERVER_PORT);

    // Bind the socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        exit(1);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server is listening on port %d...\n", SERVER_PORT);

    while (1) {
        // Accept a new connection
        client_address_size = sizeof(client_address);
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_size)) < 0) {
            perror("accept");
            exit(1);
        }

        // Receive data from the client
        if ((bytes_received = recv(new_socket, NULL, 0, 0)) < 0) {
            perror("recv");
            exit(1);
        }

        // Print out a message when a connection is established
        printf("Connected to client with address: %s\n", inet_ntoa(client_address.sin_addr));

        // Close the connection
        close(new_socket);
    }

    return 0;
}