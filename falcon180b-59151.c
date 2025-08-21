//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 100

int main(int argc, char *argv[]) {
    int listening_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX];
    int addrlen = sizeof(client_addr);
    int opt = 1;

    // Create socket
    listening_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listening_socket == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(listening_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Fill in server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to an address and port
    if (bind(listening_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listening_socket, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept a connection
        client_socket = accept(listening_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (client_socket == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Send a message to the client
        sprintf(buffer, "Welcome to the server, my love. ");
        send(client_socket, buffer, strlen(buffer), 0);

        // Receive a message from the client
        memset(buffer, 0, MAX);
        recv(client_socket, buffer, MAX, 0);

        // Print the received message
        printf("Client message: %s\n", buffer);

        // Close the client socket
        close(client_socket);
    }

    return 0;
}