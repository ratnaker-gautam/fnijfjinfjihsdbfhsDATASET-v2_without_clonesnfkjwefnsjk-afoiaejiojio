//GEMINI-pro DATASET v1.0 Category: Networking ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    int addrlen = sizeof(struct sockaddr_in);
    char buffer[1024];

    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server_socket < 0) {
        perror("socket");
        return 1;
    }

    // Set the server address
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(9000);

    // Bind the server socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_address, addrlen) < 0) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("listen");
        return 1;
    }

    while (1) {
        // Accept an incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &addrlen);
        if (client_socket < 0) {
            perror("accept");
            return 1;
        }

        // Receive a message from the client
        if (recv(client_socket, buffer, sizeof(buffer), 0) < 0) {
            perror("recv");
            return 1;
        }

        // Print the message from the client
        printf("Received message: %s\n", buffer);

        // Send a message back to the client
        if (send(client_socket, buffer, strlen(buffer), 0) < 0) {
            perror("send");
            return 1;
        }

        // Close the client socket
        close(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}